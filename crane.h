#ifndef Crane_H
#define Crane_H

#include <QPointF>

class ElementScene;
class QGraphicsScene;

class Crane
{
public:
	enum DistanceType
	{
		Front = 0,
		Back
	};

private:
	DistanceType mDistanceType = Front;
	QPointF mPos;

	ElementScene *mCrane = nullptr, *mCraneHook = nullptr;

public:
	Crane(DistanceType type,  QPointF pos, QGraphicsScene* scene);
	QPointF pos(){ return mPos; }
	bool isFront(){ return Front == mDistanceType; }
};

#endif // Crane_H
