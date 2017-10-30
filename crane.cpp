#include "crane.h"
#include "svg.h"
#include "serial.h"
#include "scenemarker.h"
#include "pool.h"
#include "package.h"


Crane::Crane(QPointF pos, QGraphicsScene* scene, const Params& p) :
	ControlElement(scene, ControlElement::TCrane)
{
	mCrane = new Svg(":/res/crane.svg", scene);
	mCraneHook = new Svg(":/res/crane_hook.svg", scene);
	mParams = p;

	setVisualX(pos.x());
	setVisualY(pos.y());

	addSvg(mCrane);
	addSvg(mCraneHook);

	mMarker = new SceneMarker;
	updateVisuals(scene);
}

bool Crane::attach(Package* p)
{
	if( mPackage )
		return false;

	mPackage = p;
	mPackage->setRotation(0);

	return true;
}

bool Crane::detach()
{
	if( !mPackage )
		return false;
	mPackage = nullptr;
	return true;
}

void Crane::updateVisuals(QGraphicsScene* scene)
{
	QRectF r = mCrane->rect();
	r.moveTo(mCrane->pos());
	updateSelectionRect(r);

	if( mMarker )
	{
		QRectF r = mCraneHook->rect();
		mMarker->update( pos() + QPointF(0, r.bottom()), scene );
	}

	if( mPackage)
	{
		QPointF p = QPointF( mCraneHook->pos().x() + mCraneHook->center().x(), mCraneHook->pos().y() + mCraneHook->rect().height() + mPackage->handleHeight() );
		mPackage->setPos(p);
	}
}



void Crane::setVisualX(float x)
{
	mPosition.setX(x);

	QPointF p = QPointF(x - mCrane->rect().width() * 0.5f, mCrane->pos().y());
	mCrane->setPos(p);
	mCraneHook->setPos( QPointF(p.x(), mCraneHook->pos().y()) );
	updateVisuals();
}

void Crane::setVisualY(float y)
{
	mPosition.setY(y);

	QPointF p = QPointF(mCrane->pos().x(), mCrane->pos().y() + y);
	mCraneHook->setPos(p);
	updateVisuals();
}

void Crane::pathGotoH(float p, uint msec)
{
	PathNode node;
	node.isH = true;
	node.msec = msec;
	node.pos = p;
	mPath.append(node);
}

void Crane::pathGotoV(float p, Pool* pool, bool isPick, uint msec)
{
	PathNode node;
	node.isH = false;
	node.msec = msec;
	node.pos = p;
	node.pool = pool;
	node.isPick = isPick;
	mPath.append(node);
}

bool Crane::pathCheck()
{
	for( QList<PathNode>::iterator it = mPath.begin(); it != mPath.end(); it ++)
	{
		if( !it->pool )
			continue;

		if( it->isPick )
		{
			if( !it->pool->package() || mPackage )
				return false;
		}else
		{
			if( it->pool->package() || !mPackage )
				return false;
		}
	}

	return true;
}

// called when when crane arrived on destination (horizontal or vertical) position
// and returns true if switched to the next node
bool Crane::onPathNode(bool isH, uint msec, Serial* serial)
{
	if( !isPath() )
		return false;

	PathNode& node = *mPathIt;
	if(node.isH != isH)
		// ups! recieved signal is not for us...
		return false;


	// if there is no delay on this position
	// move to next
	if( !node.msec )
	{
		nextNode(serial);
		return true;
	}

	// calculate when delay will expire
	node.when = node.msec + msec;
	return false;
}

// msec is miliseconds since starting of the program
void Crane::pathUpdate(ulong msec, Serial* serial)
{
	if( !mPath.count() )
		return;

	if( mPathIt != mPath.begin() )
		mPathIt = mPath.begin();


	PathNode& node = *mPathIt;
	if( mIsPathFinished )
	{
		// if path is finished
		// crane is stopped, so it must started again
		mIsPathFinished = false;
		serial->sendFloat( node.isH ? Cmd::CraneGotoH : Cmd::CraneGotoV, node.pos);
		return;
	}

	// picking and droping packages only on vertical movement
	if( node.pool && !node.isH )
	{
		Package* p = node.isPick ? node.pool->package() : mPackage;
		float cy = mCraneHook->pos().y() + mCraneHook->rect().height() + p->handleHeight();
		float py = node.pool->center().y();

		// dropping
		if(node.isPick)
		{
			if( cy < py )
			{
				// picking
				attach( node.pool->pickPackage() );
				node.pool = nullptr;
			}
		}else
		{
			if( cy > py)
			{
				// dropping
				node.pool->dropPackage(mPackage);
				detach();
				node.pool = nullptr;
			}
		}
	}


	if( !node.when )
		return;

	// if delay expired - move to next path node
	if( msec >= node.when )
		nextNode(serial);
}

// switch to next movement node
bool Crane::nextNode(Serial* serial)
{
	mPathIt = mPath.erase(mPathIt);

	// if there is no path nodes left - clear the path
	if(mPathIt == mPath.end())
	{
		mIsPathFinished = true;
		return true;
	}

	// send to the controller new command for movement
	const PathNode& node = *mPathIt;
	serial->sendFloat( node.isH ? Cmd::CraneGotoH : Cmd::CraneGotoV, node.pos);

	return false;
}



