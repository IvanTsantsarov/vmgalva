#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QFontMetricsF>
#include "logger.h"
#include "macros.h"
#include "label.h"

#include "clock.h"

#define TIME_COL QColor(100, 100, 200, 200)
#define TIME_UP_COL QColor(200, 100, 100, 200)
#define TIME_REQ_COL QColor(50, 50, 50, 200)
#define TIME_ADD_COL QColor(50, 100, 50, 200)
#define CLOCK_FONT_SIZE 220

QString Clock::sec2str(int s, int m, int h, bool isPlus)
{
    if( s < 0) {
        return QString("-:--:--");
    }

    return QString("%1%2:%3:%4")
            .arg(isPlus ? "+" : "")
            .arg(h, 1, 10, QChar('0') )
            .arg(m, 2, 10, QChar('0') )
            .arg(s, 2, 10, QChar('0') );
}

void Clock::rebuildFromSec(int &sec, int &minutes, int &hours)
{
    hours = sec / 3600;

    int hs = hours * 3600;
    minutes = (sec - hs) / 60;

    int ms = minutes * 60;
    sec = sec - hs - ms;
}

QString Clock::stringFromSec(int sec)
{
    int s = sec;
    int m, h;
    if( s >= 0 ) {
        rebuildFromSec(s, m, h);
    }

    return sec2str(s, m, h);
}

Clock::Clock(QGraphicsScene* scene, const QPointF& pos, float len)
{
	mPos = pos;
	mLenght = len;

    QFont f = scene->font();
    f.setPixelSize(CLOCK_FONT_SIZE);

    mTime = new Label( scene, f);
    mTime->setBrushText(TIME_COL);

    mTimeUp = new Label( scene, f);
    mTimeUp->setBrushText(TIME_UP_COL);

    mTimeReq = new Label( scene, f);
    mTimeReq->setBrushText(TIME_REQ_COL);


    mTimeAdd = new Label( scene, f);
    mTimeAdd->setBrushText(TIME_ADD_COL);

//    mTime->setZValue(10);
//    mTimeUp->setZValue(10);
//    mTimeReq->setZValue(10);
//    mTimeAdd->setZValue(10);
}

Clock::~Clock()
{
	delete mTime;
	delete mTimeUp;
	delete mTimeReq;
	delete mTimeAdd;
}

void Clock::start(bool isShow, int secReq, int secInitial)
{
    if( isShow ) {
        mTime->show();
        mTime->setBrushText(TIME_COL);
    }else {
        mTime->hide();
    }

    if( secInitial < 0)
    {
        mMsecStarted = static_cast<int>(gLog.msec()) - (mSec - secInitial) * 1000;
        update();
        return;
    }


	mIsActive = true;
    mMsecStarted = static_cast<int>(gLog.msec());

    mSecInitial = secInitial;
	mSec = 0;
	mMin = 0;

    setRequired(secReq, isShow);
}

void Clock::setRequired(int secReq, bool isShow)
{
    if( secReq && isShow )
        mTimeReq->show();
    else
        mTimeReq->hide();

    mSecReq = secReq;
    mRequiredStr = stringFromSec(mSecReq);
    mTimeReq->setText(mRequiredStr);

    update();
}

void Clock::toRequered()
{
    mMsecStarted -= mSecReq * 1000;
}

uint Clock::elapsed()
{
    return mHours*3600 + mMin*60 + mSec;
}

void Clock::stop()
{
	mIsActive = false;
	mTime->hide();
	mTimeReq->hide();
	mTimeUp->hide();
	mTimeAdd->hide();
	update();
}

void Clock::update()
{
	if( !mIsActive )
		return;

    QFontMetricsF fm(mTime->font());
    qreal h = fm.height();
    qreal w;

    mSec = qRound( static_cast<float>(gLog.msec() - mMsecStarted) * 0.001f );

    if( mSecReq )
    {
        w = fm.size(Qt::TextSingleLine, mRequiredStr).width();
        mTimeReq->setPos(QPointF(mPos.x() + (mLenght - w) / 2, mPos.y() - 2.25*h));
        mTime->setBrushText(mSec > mSecReq ? TIME_UP_COL : TIME_REQ_COL);

        if( mSecMax > 0 && mSec > mSecMax ) {
            mTime->startBlink(400, 200);
        } else {
            mTime->stopBlink(false);
        }

    } else {
        mTime->setBrushText( TIME_COL );
    }

    rebuildFromSec(mSec, mMin, mHours);

    QString str = toString();
    w = fm.size(Qt::TextSingleLine, str).width();
    mTime->setText(str);

    mTime->setPos(QPointF(mPos.x() + (mLenght - w) / 2, mPos.y() - h));
}

void Clock::setPos(QPointF pt)
{
    mPos = pt;
    update();
}

QString Clock::toString(bool isPlus)
{
    return sec2str(mSec, mMin, mHours, isPlus);
}

void Clock::save(QByteArray &ba)
{
    BYTE_ARRAY_APPEND(ba, mIsActive);

    if( mIsActive )
    {
        BYTE_ARRAY_APPEND(ba, mSecMax);
        BYTE_ARRAY_APPEND(ba, mSecReq);
        uint sec = toSec();
        BYTE_ARRAY_APPEND(ba, sec);
    }
}

void Clock::load(QByteArray &ba, int &pos)
{
    BYTE_ARRAY_READ(ba, mIsActive, pos);

    if( mIsActive )
    {
        BYTE_ARRAY_READ(ba, mSecMax, pos);
        BYTE_ARRAY_READ(ba, mSecReq, pos);
        BYTE_ARRAY_READ(ba, mSec, pos);
    }
}

int Clock::secondsOvertime()
{
    if( !mSecReq ) {
        return 0;
    }

    if( mSec > mSecReq ) {
        return mSec - mSecReq;
    }

    return 0;
}

void Clock::showRequired(bool is)
{
    if( mIsActive ) {

        if( mSecReq && is ) {
            mRequiredStr = stringFromSec(mSecReq);
            mTimeReq->setText(mRequiredStr);
            mTimeReq->show();
        } else  {
            mTimeReq->hide();
        }
    }
}
