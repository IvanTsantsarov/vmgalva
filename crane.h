#ifndef Crane_H
#define Crane_H

#include <QPointF>

class Svg;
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
	QPointF mCurrentPos;

	Svg *mCrane = nullptr, *mCraneHook = nullptr;

public:
	Crane(DistanceType type,  QPointF pos, QGraphicsScene* scene);

	void setVisualX(float x);
	void setVisualY(float y);

	bool isFront(){ return Front == mDistanceType; }
};

#endif // Crane_H
