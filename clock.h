#ifndef CLOCK_H
#define CLOCK_H

#include <QRectF>

class QTime;
class QGraphicsScene;
class QGraphicsSimpleTextItem;

class Clock
{
	// updatable
	QGraphicsSimpleTextItem* mTime = nullptr; // current time
	QGraphicsSimpleTextItem* mTimeUp = nullptr;	// time above the required time

	// non updatable
	QGraphicsSimpleTextItem* mTimeReq = nullptr;	// required time
	QGraphicsSimpleTextItem* mTimeAdd = nullptr;	// added above required time

	bool mIsActive = false;
	uint mSecReq = 0;
	QPointF mPos;
	float mLenght;

	static QString sec2str(uint seconds, bool isPlus = false);

	void rebuildFromSec(uint sec = 0);

	uint mMsecStarted = 0;
	uint mSecInitial = 0;
	uint mSec = 0;
	uint mMin = 0;

public:
	Clock(QGraphicsScene* scene, const QPointF& pos, float len);
	~Clock();
	void start(uint secReq = 0, uint secInitial = 0);
	uint elapsed(); // elapsed seconds
	void stop();
	void update();

};

#endif // CLOCK_H
