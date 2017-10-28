#include "crane.h"
#include "svg.h"
#include "serial.h"


Crane::Crane(QPointF pos, QGraphicsScene* scene) :
	ControlElement(scene, ControlElement::Crane)

{
	mCrane = new Svg(":/res/crane.svg", scene);
	mCraneHook = new Svg(":/res/crane_hook.svg", scene);

	setVisualX(pos.x());
	setVisualY(pos.y());

	addSvg(mCrane);
	addSvg(mCraneHook);
	updateSelection();
}

void Crane::updateSelection()
{
	QRectF r = mCrane->rect();
	r.moveTo(mCrane->pos());
	updateSelectionRect(r);
}



void Crane::setVisualX(float x)
{
	mPosition.setX(x);

	QPointF p = QPointF(x - mCrane->rect().width() * 0.5f, mCrane->pos().y());
	mCrane->setPos(p);
	mCraneHook->setPos( QPointF(p.x(), mCraneHook->pos().y()) );
	updateSelection();
}

void Crane::setVisualY(float y)
{
	mPosition.setY(y);

	QPointF p = QPointF(mCrane->pos().x(), mCrane->pos().y() + y);
	mCraneHook->setPos(p);
	updateSelection();
}

void Crane::pathGotoH(float p, uint msec)
{
	PathNode node;
	node.isH = true;
	node.msec = msec;
	node.pos = p;
	mPath.append(node);
}

void Crane::pathGotoV(float p, uint msec)
{
	PathNode node;
	node.isH = false;
	node.msec = msec;
	node.pos = p;
	mPath.append(node);
}

void Crane::pathStart()
{
	Q_ASSERT(mPath.count());
	mPathIndex = 0;
}

// called when when crane arrived on destination (horizontal or vertical) position
// and returns true if switched to the next node
bool Crane::onPathNode(bool isH, uint msec, Serial* serial)
{
	if( !isPath() )
		return false;

	PathNode& node = mPath[mPathIndex];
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
	if( !isPath() )
		return;

	const PathNode& node = mPath[mPathIndex];
	if( !node.msec )
		return;

	// if delay expired - move to next path node
	if( msec >= node.when )
		nextNode(serial);
}

// switch to next movement node
bool Crane::nextNode(Serial* serial)
{
	mPathIndex ++;

	// if there is no path nodes left - clear the path
	if(mPathIndex >= mPath.count())
	{
		pathClear();
		return true;
	}

	// send to the controller new command for movement
	const PathNode& node = mPath[mPathIndex];
	serial->sendFloat( node.isH ? Cmd::CraneGotoH : Cmd::CraneGotoV, node.pos);

	return false;
}


