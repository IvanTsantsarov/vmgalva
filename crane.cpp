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
	addSelectionRect(mCrane->rect());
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

void Crane::gotoH(float p, uint msec)
{
	PathNode node;
	node.isH = true;
	node.msec = msec;
	node.pos = p;
	mPath.append(node);
}

void Crane::gotoV(float p, uint msec)
{
	PathNode node;
	node.isH = false;
	node.msec = msec;
	node.pos = p;
	mPath.append(node);
}

void Crane::startPath()
{
	Q_ASSERT(mPath.count());
	mPathIndex = 0;
}

bool Crane::onArrived(bool isH, uint msec, Serial* serial)
{
	if( !isPath() )
		return false;

	PathNode& node = mPath[mPathIndex];
	if(node.isH != isH)
		return false;


	if( !node.msec )
	{
		nextNode(serial);
		return true;
	}

	node.when = node.msec + msec;
	return false;
}

void Crane::update(ulong msec, Serial* serial)
{
	if( !isPath() )
		return;

	const PathNode& node = mPath[mPathIndex];
	if( !node.msec )
		return;

	if( msec >= node.when )
		nextNode(serial);
}


bool Crane::nextNode(Serial* serial)
{
	mPathIndex ++;
	if(mPathIndex >= mPath.count())
	{
		clearPath();
		return true;
	}

	const PathNode& node = mPath[mPathIndex];

	serial->sendFloat( node.isH ? Cmd::CraneGotoH : Cmd::CraneGotoV, node.pos);
	return false;
}


