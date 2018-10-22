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
    int mSecReq = 0;
	QPointF mPos;
	float mLenght;

    static QString sec2str(int s, int m, int h, bool isPlus = false);

    static void rebuildFromSec(int& sec, int& minutes, int& hours);

    qint64 mMsecStarted = 0;
    int mSecInitial = 0;
    int mSec = 0;
    int mMin = 0;
    int mHours = 0;

    QString mRequiredStr;

public:
	Clock(QGraphicsScene* scene, const QPointF& pos, float len);
	~Clock();
    void start(int secReq = 0, int secInitial = 0);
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
