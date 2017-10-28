#ifndef Crane_H
#define Crane_H

#include <QPointF>
#include "controlelement.h"

class Serial;
class Svg;
class QGraphicsScene;

class Crane : public ControlElement
{
	struct PathNode
	{
		float pos;
		bool isH; // is horizontal or vertical
		uint msec = 0; // delay after arriving
		uint when = 0; // when to lieve this position
	};


	QList<PathNode> mPath;
	int mPathIndex = -1; // -1 : path is not started


private:

	QPointF mPosition;

	Svg *mCrane = nullptr, *mCraneHook = nullptr;

	void updateSelection();
	bool nextNode(Serial* serial);
public:
	Crane(QPointF pos, QGraphicsScene* scene);

	void setVisualX(float x);
	void setVisualY(float y);

	QPointF pos() { return mPosition;}

	void clearPath(){ mPath.clear(); mPathIndex = -1; }
	void gotoH(float p, uint msec = 0); // add to path a horizontal node, msec is delay on this node
	void gotoV(float p, uint msec = 0); // add to path a vertical node, msec is delay on this node
	void startPath();

	bool onArrived(bool isH, uint msec, Serial* serial);
	inline bool isPath(){ return mPathIndex >= 0; }
	void update(ulong msec, Serial* serial);
};

#endif // Crane_H
