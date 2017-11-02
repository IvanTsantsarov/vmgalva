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
	QTime* mClock = nullptr;
	uint mSecReq = 0;
	QPointF mPos;
	float mLenght;

	static QString sec2str(uint seconds, bool isPlus = false);

public:
	Clock(QGraphicsScene* scene, const QPointF& pos, float len);
	~Clock();
	void start(uint secReq = 0);
	void stop();
	void update();

};

#endif // CLOCK_H
