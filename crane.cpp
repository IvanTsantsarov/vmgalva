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


