#include "crane.h"
#include "elementscene.h"


Crane::Crane(Crane::DistanceType type, QPointF pos, QGraphicsScene* scene)
{
	mCrane = new ElementScene(":/res/crane.svg", scene);
	mCraneHook = new ElementScene(":/res/crane_hook.svg", scene);

	setVisualX(pos.x());
	setVisualY(pos.y());

	mDistanceType = type;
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
