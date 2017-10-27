#ifndef Crane_H
#define Crane_H

#include <QPointF>
#include "controlelement.h"

class Svg;
class QGraphicsScene;

class Crane : public ControlElement
{
public:
	enum DistanceType
	{
		Front = 0,
		Back
	};

private:
	DistanceType mDistanceType = Front;
	QPointF mPosition;

	Svg *mCrane = nullptr, *mCraneHook = nullptr;

	void updateSelection();
public:
	Crane(DistanceType type,  QPointF pos, QGraphicsScene* scene);

	void setVisualX(float x);
	void setVisualY(float y);

	bool isFront(){ return Front == mDistanceType; }
	QPointF pos() { return mPosition;}
};

#endif // Crane_H
