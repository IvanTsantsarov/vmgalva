#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QFontMetricsF>
#include "logger.h"

#include "clock.h"

#define TIME_COL QColor(100, 100, 200, 200)
#define TIME_UP_COL QColor(100, 50, 50, 200)
#define TIME_REQ_COL QColor(50, 50, 50, 200)
#define TIME_ADD_COL QColor(50, 100, 50, 200)

QString Clock::sec2str(uint seconds, bool isPlus)
{
	uint minutes = seconds / 60;
	seconds -= minutes * 60;
	return QString("%1%2:%3").arg(isPlus ? "+" : "").arg(minutes, 1, 10, QChar('0') ).arg(seconds, 2, 10, QChar('0') );
}

void Clock::rebuildFromSec(uint sec)
{
	mSec = sec + mSecInitial;
	mMin = mSec / 60;
	mSec = mSec - mMin * 60;
}

Clock::Clock(QGraphicsScene* scene, const QPointF& pos, float len)
{
	mPos = pos;
	mLenght = len;

    QFont f = scene->font();
    f.setPixelSize(180);

	mTime = scene->addSimpleText("");
	mTime->setBrush(TIME_COL);
	mTimeUp = scene->addSimpleText("");
	mTimeUp->setBrush(TIME_UP_COL);
    mTime->setFont(f);

	mTimeReq = scene->addSimpleText("");
	mTimeReq->setBrush(TIME_REQ_COL);
    mTimeReq->setFont(f);

    mTimeAdd = scene->addSimpleText("");
	mTimeAdd->setBrush(TIME_ADD_COL);
    mTimeAdd->setFont(f);
}

Clock::~Clock()
{
	delete mTime;
	delete mTimeUp;
	delete mTimeReq;
	delete mTimeAdd;
}

void Clock::start(uint secReq, uint secInitial)
{
	mIsActive = true;
	mSecReq = secReq;
	mTime->show();

    if( secReq )
        mTimeReq->show();
    else
        mTimeReq->hide();

	mMsecStarted = gLog.msec();
	mSecInitial = secInitial;
	mSec = 0;
	mMin = 0;
	rebuildFromSec();

	update();
}

uint Clock::elapsed()
{
	return mMin * 60 + mSec;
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
	float h = fm.height();
	float chW = fm.width("0") * 0.5f;

	uint sec = (gLog.msec() - mMsecStarted) / 1000;
	rebuildFromSec(sec);

	mTime->setPos(QPointF(mPos.x() + chW, mPos.y() - h));
	mTime->setText(sec2str(elapsed()));


    if( mSecReq )
    {
        QString str = sec2str(mSecReq);
        float w = fm.width(str);

        mTimeReq->setPos(QPointF(mPos.x() + mLenght - w - chW, mPos.y() - h));
        mTimeReq->setText(str);
    }
}
