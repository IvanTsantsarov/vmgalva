#ifndef CLOCK_H
#define CLOCK_H

#include <QRectF>
#include <QString>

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

    static QString sec2str(uint s, uint m, uint h, bool isPlus = false);

    static void rebuildFromSec(uint& sec, uint& minutes, uint& hours);

	uint mMsecStarted = 0;
	uint mSecInitial = 0;
	uint mSec = 0;
	uint mMin = 0;
    uint mHours = 0;

    QString mRequiredStr;

public:
	Clock(QGraphicsScene* scene, const QPointF& pos, float len);
	~Clock();
	void start(uint secReq = 0, uint secInitial = 0);
	uint elapsed(); // elapsed seconds
	void stop();
	void update();
    void setPos(QPointF pt);
    QPointF pos(){ return mPos; }
    QString toString(bool isPlus = false);
    uint toSec(){ return mSec + mMin * 60 + mHours * (60*60); }

    void save(QByteArray &ba);
    void load(QByteArray &ba, int& pos);

};

#endif // CLOCK_H
