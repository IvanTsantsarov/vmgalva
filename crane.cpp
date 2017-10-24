#include "crane.h"
#include "svg.h"


Crane::Crane(Crane::DistanceType type, QPointF pos, QGraphicsScene* scene) :
	ControlElement(scene)
{
	mCrane = new Svg(":/res/crane.svg", scene);
	mCraneHook = new Svg(":/res/crane_hook.svg", scene);

	setVisualX(pos.x());
	setVisualY(pos.y());

	mDistanceType = type;

	addSvg(mCrane);
	addSvg(mCraneHook);
	updateSelectionRect();
}

void Crane::updateSelectionRect()
{
	QRectF r = mCrane->rect();
	r.moveTo(mCrane->pos());
	setSelectionRect(r);
}


void Crane::setVisualX(float x)
{
	QPointF p = QPointF(x - mCrane->rect().width() * 0.5f, mCrane->pos().y());
	mCrane->setPos(p);
	mCraneHook->setPos( QPointF(p.x(), mCraneHook->pos().y()) );
}

void Crane::setVisualY(float y)
{
	QPointF p = QPointF(mCrane->pos().x(), mCrane->pos().y() + y);
	mCraneHook->setPos(p);
}
