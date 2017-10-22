#include "crane.h"
#include "elementscene.h"


Crane::Crane(Crane::DistanceType type, QPointF pos, QGraphicsScene* scene)
{
	mCrane = new ElementScene(":/res/crane.svg", scene);
	mCraneHook = new ElementScene(":/res/crane_hook.svg", scene);

	mDistanceType = type;
}
