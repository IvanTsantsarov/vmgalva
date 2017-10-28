#ifndef Crane_H
#define Crane_H

#include <QPointF>
#include "controlelement.h"

class Serial;
class SceneMarker;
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
	QList<PathNode>::iterator mPathIt;

	SceneMarker * mMarker = nullptr;


	// crane's tool position
	QPointF mPosition;

	Svg *mCrane = nullptr, *mCraneHook = nullptr;

	void updateVisuals(QGraphicsScene* scene = nullptr);
	bool nextNode(Serial* serial);
	bool mIsPathFinished = true;
public:
	Crane(QPointF pos, QGraphicsScene* scene);

	// returns current position of the crane's tool
	QPointF pos() { return mPosition;}

	// update visual position of the crane
	// comming from the controller
	void setVisualX(float x);
	void setVisualY(float y);

	// Path functions
	void pathClear(){ mPath.clear(); mIsPathFinished = true; }
	void pathGotoH(float p, uint msec = 0); // add to path a horizontal node, msec is delay on this node
	void pathGotoV(float p, uint msec = 0); // add to path a vertical node, msec is delay on this node


	bool onPathNode(bool isH, uint msec, Serial* serial);
	inline bool isPath(){ return mPathIt != mPath.end(); }
	void pathUpdate(ulong msec, Serial* serial);
};

#endif // Crane_H
