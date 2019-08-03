#ifndef CLOCK_H
#define CLOCK_H

#include <QRectF>
#include <QString>

class QTime;
class QGraphicsScene;
class Label;

class Clock
{
	// updatable
    Label* mTime = nullptr; // current time
    Label* mTimeUp = nullptr;	// time above the required time

	// non updatable
    Label* mTimeReq = nullptr;	// required time
    Label* mTimeAdd = nullptr;	// added above required time

	bool mIsActive = false;
    int mSecReq = 0;
	QPointF mPos;
	float mLenght;

    static QString sec2str(int s, int m, int h, bool isPlus = false);
    static void rebuildFromSec(int& sec, int& minutes, int& hours);


    qint64 mMsecStarted = 0;
    int mSecInitial = 0;
    int mSecMax = 0;
    int mSec = 0;
    int mMin = 0;
    int mHours = 0;

    QString mRequiredStr;

public:
	Clock(QGraphicsScene* scene, const QPointF& pos, float len);
	~Clock();
    void start(bool isShow = true, int secReq = 0, int secInitial = 0, int secMax = 0);
	uint elapsed(); // elapsed seconds
	void stop();
	void update();
    void setPos(QPointF pt);
    void setRequired(int secReq, bool isShow = true);
    void setMax(int secMax = 0){ mSecMax = secMax; }
    void toRequered();
    QPointF pos(){ return mPos; }
    QString toString(bool isPlus = false);
    uint toSec(){ return mSec + mMin * 60 + mHours * (60*60); }
    static QString stringFromSec(int sec);

    void save(QByteArray &ba);
    void load(QByteArray &ba, int& pos);
    int secondsOvertime();
    void showRequired(bool is);

};

#endif // CLOCK_H
