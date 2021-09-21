#include <QSettings>
#include <QGraphicsLineItem>
#include "crane.h"
#include "package.h"
#include "svg.h"
#include "ethernet.h"
#include "line.h"
#include "scenemarker.h"
#include "logger.h"
#include "pool.h"
#include "arrow.h"
#include "label.h"
#include "diranim.h"
#include "Controller/Arduino/defines.h"
#include "macros.h"


#define VISUAL_PEN_PATH QPen(QColor(200, 50, 50, 50), 50, Qt::DotLine, Qt::RoundCap )


#define VISUAL_PROGRESS_RADIUS 100
#define VISUAL_PROGRESS_PEN QPen( QColor(50, 50, 200, 100), 10)
#define VISUAL_PROGRESS_BRUSH QColor(50, 50, 200, 50)

#define VISUAL_ARROW_PEN QPen( QColor(150, 100, 150, 100), 15)

#define VISUAL_PEN_STATUS QPen( QColor(100, 100, 100, 100), 10)
#define VISUAL_BRUSH_STATUS QColor(191, 142, 36, 200)
#define VISUAL_BRUSH_STATUS_BACK QColor(255, 255, 255, 200)

#define CRANE_AREA_START_BLINK_INTERVAL 300

Crane::Crane(const QString& name, QColor color, uchar index, QPointF pos, QGraphicsScene* scene, Line *line) :
    ControlElement(scene, ControlElement::Type::Crane, index),
    mLine(line)
{
	mName = name;
	mColor = color;
	mCrane = new Svg(":/res/crane.svg", scene);
    mCrane->setZValue(1);
	mCraneHook = new Svg(":/res/crane_hook.svg", scene);
    mCraneHook->setZValue(1);
	mScene = scene;
    mPathIt = mPath.end();
    mTasksIt = mTasks.end();

    mWaitLeft = new Svg(":/res/wait_left.svg", scene);
    mWaitLeft->show(false);
    mWaitRight = new Svg(":/res/wait_right.svg", scene);
    mWaitRight->show(false);

	QFont f = mScene->font();
	//f.setBold(true);
	// f.setPixelSize(15);
	mVisualStatus = new Label(scene, f);
	mVisualStatus->setPenText(Qt::NoPen);
	mVisualStatus->setBrushText(VISUAL_BRUSH_STATUS);
	mVisualStatus->setPenBack(VISUAL_PEN_STATUS);
	mVisualStatus->setBrushBack(VISUAL_BRUSH_STATUS_BACK);

    // load escape sign
    mEscape = new Svg(":/res/escape.svg", scene);
    mEscape->setZValue(5);
    mEscape->startBlink(600, 300);
    mEscape->hide();

    // waiting for pool to be free or to package to arrive
    mWaitTask = new Svg(":/res/wait_on.svg", scene);
    mWaitTask->setZValue(5);
    mWaitTask->startBlink(600, 300);
    mWaitTask->hide();

	mNameText = mScene->addSimpleText(mName);
	mNameText->setPen(Qt::NoPen);

	mColor.setAlpha(100);
	mNameText->setBrush(mColor);

	mVisualProgress = mScene->addEllipse(-VISUAL_PROGRESS_RADIUS, -VISUAL_PROGRESS_RADIUS,
										VISUAL_PROGRESS_RADIUS*2, VISUAL_PROGRESS_RADIUS*2,
										VISUAL_PROGRESS_PEN,
										VISUAL_PROGRESS_BRUSH );
	mVisualProgress->hide();


    mVisualProgressTxt = new Label(scene, f );
    mVisualProgressTxt->setPenText( Qt::NoPen );
    mVisualProgressTxt->setBrushText( VISUAL_PROGRESS_PEN.color() );
    mVisualProgressTxt->setPenBack( VISUAL_PROGRESS_PEN );
    mVisualProgressTxt->setBrushBack( VISUAL_BRUSH_STATUS_BACK );
    mVisualProgressTxt->hide();

	setVisualX(pos.x());
	setVisualY(pos.y());

	addSvg(mCrane);
	addSvg(mCraneHook);

    mCrane->setColor(color);
    mCraneHook->setColor(color);

    mVisualArrowH = new Arrow(scene, true, VISUAL_ARROW_PEN, index % 2 ? -1 : 1);
	mVisualArrowV = new Arrow(scene, false, VISUAL_ARROW_PEN, 0);

    mDirAnimH = new DirAnim(scene, true, 5, 250, 250);
    mDirAnimV = new DirAnim(scene, false, 5, 250, 250);

	// crate area
	mArea = mScene->addRect(mParams.mArea);
	QColor c = mColor;
	c.setAlpha(30);
	mArea->setBrush( QBrush(c, ControlElement::index() ? Qt::BDiagPattern : Qt::FDiagPattern) );
	c.setAlpha(100);
	mArea->setPen(c);

	// create start area
	QColor cRectIn, cRectOut, cName;
	cRectIn = cRectOut = cName = mColor;
	cRectIn.setAlpha(50);
	cRectOut.setAlpha(100);
	cName.setAlpha(150);
    mAreaStart = mScene->addRect( mParams.areaStart(), cRectOut, cRectIn ) ;
    mAreaStart->setZValue(2);


	mAreaStartText = mScene->addSimpleText(mName);
    mAreaStartText->setPen(Qt::NoPen);
    mAreaStartText->setBrush(cName);
    mAreaStartText->setFont(f);
    //mAreaStartText->setZValue(101);

    showArea(false);
    showAreaStart(false);
    updateVisuals();
}

Crane::~Crane()
{
    stop();
    pathClear();

    delete mWaitLeft;
    delete mWaitRight;
    delete mVisualStatus;
    delete mVisualArrowH;
    delete mVisualArrowV;
    delete mArea;
    delete mAreaStart;
    delete mAreaStartText;
    delete mDirAnimH;
    delete mDirAnimV;

    delete mCraneHook;
    delete mCrane;
}

void Crane::setParams(const Crane::Params& p)
{
	mParams = p;

	// update area
	mArea->setRect(mParams.mArea);

    QRectF r = mParams.areaStart();
    r.moveTo(0, mCrane->rect().height() - 300);
    mAreaStart->setRect(r);
	QRectF rt = mAreaStartText->boundingRect();
	mAreaStartText->setPos(r.topLeft().x() + (r.width() - rt.width()) * 0.5f, r.bottom() - rt.height());
}

void Crane::showArea(bool isShow)
{
	mArea->setVisible(isShow);
}

void Crane::setVisualStatus(const QString& text)
{
    mVisualStatus->show(!text.isEmpty());
    mVisualStatus->setText(text);
}

void Crane::setVisualProgress(float pr, const QString& txt)
{
    if( pr > 0.99f ) {
        if( mVisualProgress->isVisible() ) {
            mVisualProgress->hide();
            mVisualProgressTxt->hide();
        }
    } else {
        mVisualProgress->setSpanAngle(pr * (360.0f * 16.0f));
        mVisualProgressTxt->setText( txt );

        if( !mVisualProgress->isVisible() ){
            mVisualProgress->show();
            mVisualProgressTxt->show();
        }

    }
}

void Crane::Params::Dimension::save(QSettings *s, const QString &section)
{    
    s->setValue( QString( "%1/is_prim").arg(section), mLaser.mIsPrimary );
    s->setValue( QString( "%1/is_op").arg(section), mLaser.mIsOposite );
    s->setValue( QString( "%1/dp").arg(section), mLaser.mDistP );
    s->setValue( QString( "%1/ds").arg(section), mLaser.mDistS );
    s->setValue( QString( "%1/corr").arg(section), mLaser.mCorrection );

    s->setValue( QString( "%1/fast_v").arg(section), mFastV );
    s->setValue( QString( "%1/slow_v").arg(section), mSlowV );
    s->setValue( QString( "%1/sim_v").arg(section), mSimV );
    s->setValue( QString( "%1/sim_a").arg(section), mSimA);
    s->setValue( QString( "%1/sim_f").arg(section), mSimF);

    s->setValue( QString( "%1/is_smooth").arg(section), mIsSmoothMeasure);
    s->setValue( QString( "%1/device").arg(section), (int)mDevice);
    s->setValue( QString( "%1/sw_count").arg(section), mSwitches.count());

    int i = 0;
    foreach( Crane::Params::SwitchParams* swp, mSwitches )
    {
        s->setValue( QString("%1/sw_count/sw%2/normal_on").arg(section).arg(i), swp->mIsNormalOn);
        s->setValue( QString("%1/sw_count/sw%2/pin").arg(section).arg(i), swp->mPin);
        s->setValue( QString("%1/sw_count/sw%2/pos").arg(section).arg(i), (int)swp->mPos);
        i ++;
    }

    s->setValue( QString( "%1/is_adapt").arg(section), mIsAdaptive);
    s->setValue( QString( "%1/adapt_dist").arg(section), mAdaptiveDist);
    s->setValue( QString( "%1/adapt_error").arg(section), mAdaptiveError);
    s->setValue( QString( "%1/adapt_step").arg(section), mAdaptiveStep);

    s->setValue( QString( "%1/dist_stop").arg(section), mDistStop);
    s->setValue( QString( "%1/dist_slow").arg(section), mDistSlow);

    s->setValue(QString( "%1/serial_type").arg(section), int(mSerialType));
    s->setValue(QString( "%1/serial_index").arg(section), mSerialIndex);
    s->setValue(QString( "%1/serial_br").arg(section), int(mSerialBaudrate));
    s->setValue(QString( "%1/serial_rx").arg(section), mSerialRX);
    s->setValue(QString( "%1/serial_tx").arg(section), mSerialTX);
}

void Crane::Params::Dimension::load(QSettings *s, const QString &section )
{
    mLaser.mIsPrimary = s->value( QString( "%1/is_prim").arg(section) ).toBool();
    mLaser.mIsOposite = s->value( QString( "%1/is_op").arg(section) ).toBool();
    mLaser.mDistP = s->value( QString( "%1/dp").arg(section) ).toFloat();
    mLaser.mDistS = s->value( QString( "%1/ds").arg(section) ).toFloat();
    mLaser.mCorrection = s->value( QString( "%1/corr").arg(section) ).toFloat();

    mSlowV = s->value( QString( "%1/slow_v").arg(section)).toUInt();
    mFastV = s->value( QString( "%1/fast_v").arg(section)).toUInt();

    mSimV = s->value( QString( "%1/sim_v").arg(section)).toUInt();
    mSimA = s->value(QString( "%1/sim_a").arg(section)).toFloat();
    mSimF = s->value(QString( "%1/sim_f").arg(section)).toFloat();

    mIsSmoothMeasure = s->value( QString( "%1/is_smooth").arg(section)).toBool();
    mDevice = (Device::Type) s->value( QString( "%1/device").arg(section)).toInt();
    int swCount = s->value( QString( "%1/sw_count").arg(section)).toInt();

    for( int i = 0 ; i < swCount; i ++)
    {
        Crane::Params::SwitchParams* swp = new Crane::Params::SwitchParams;
        swp->mIsNormalOn = s->value( QString( "%1/sw_count/sw%2/normal_on").arg(section).arg(i)).toBool();
        swp->mPin = s->value( QString( "%1/sw_count/sw%2/pin").arg(section).arg(i)).toInt();
        swp->mPos = (float)s->value( QString( "%1/sw_count/sw%2/pos").arg(section).arg(i)).toInt();
        mSwitches.append(swp);
    }

    mIsAdaptive = s->value( QString( "%1/is_adapt").arg(section)).toBool();
    mAdaptiveDist = s->value( QString( "%1/adapt_dist").arg(section)).toUInt();
    mAdaptiveError = s->value( QString( "%1/adapt_error").arg(section)).toUInt();
    mAdaptiveStep = s->value( QString( "%1/adapt_step").arg(section)).toUInt();

    mDistSlow = s->value(QString( "%1/dist_slow").arg(section)).toUInt();
    mDistStop = s->value(QString( "%1/dist_stop").arg(section)).toUInt();

    mSerialType = (SerialType)s->value(QString( "%1/serial_type").arg(section)).toInt();
    mSerialIndex = s->value(QString( "%1/serial_index").arg(section)).toInt();
    mSerialBaudrate = (SerialBaudrate)s->value(QString( "%1/serial_br").arg(section)).toInt();
    mSerialRX = s->value(QString( "%1/serial_rx").arg(section)).toUInt();
    mSerialTX = s->value(QString( "%1/serial_tx").arg(section)).toUInt();
}

float Crane::Params::Dimension::calculateTime(float pos1, float pos2)
{
    float sec = 0.0f;
    float dist = pos2 > pos1 ? pos2 - pos1 : pos1 - pos2;

    if( dist < mDistSlow) {
        sec = dist / mSlowV;
    } else {
        sec = mDistSlow / mSlowV + (dist - mDistSlow) / mFastV;
    }

    return sec;
}

void Crane::Params::Dimension::send( EthernetPort* eth,
                                     uint8_t craneIndex,
                                     Cmd cmdCraneLaser,
                                     Cmd cmdSwitchesCount,
                                     Cmd cmdSwitch,
                                     Cmd cmdDistSlow,
                                     Cmd cmdDistStop,
                                     Cmd cmdAdaptive,
                                     Cmd cmdSpeed,
                                     Cmd cmdSimA,
                                     Cmd cmdSimF )
{
    eth->sendInt(cmdDistSlow, mDistSlow, craneIndex );
    eth->sendInt(cmdDistStop, mDistStop, craneIndex );
    eth->sendShort(cmdSpeed, (uint16_t)mSimV, craneIndex );

    // send andaptive
    eth->setByte(0, (uint8_t)cmdAdaptive);
    eth->setByte(1, craneIndex );
    eth->setByte(2, mIsAdaptive );
    eth->setShort(3, mAdaptiveDist );
    eth->setByte(5, mAdaptiveError );
    eth->setByte(6, mAdaptiveStep );
    eth->sendBuffer();

    eth->sendFloat(cmdSimA, mSimA, craneIndex);
    eth->sendFloat(cmdSimF, mSimF, craneIndex);

    if( mIsSmoothMeasure )
    {
        // send software serial params
        eth->setByte(0, (uint8_t) cmdCraneLaser);
        eth->setByte(1, craneIndex);
        eth->setByte(2, (uint8_t)mDevice );
        eth->setByte(3, mSerialType);
        eth->setByte(4, mSerialBaudrate);
        eth->setByte(5, mSerialIndex);
        eth->setByte(6, mSerialRX );
        eth->setByte(7, mSerialTX );
        eth->sendBuffer();

        return;
    }

    eth->sendShort(cmdSwitchesCount, mSwitches.count(), craneIndex );
    eth->sendShort(cmdSwitchesCount, mSwitches.count(), craneIndex );
    foreach( SwitchParams* sw, mSwitches )
    {
        eth->setByte(0, (uint8_t)cmdSwitch );
        eth->setByte(1, craneIndex);
        eth->setByte(2, sw->mPin);
        eth->setByte(3, sw->mIsNormalOn);
        eth->setShort(4, sw->mPos);
        eth->sendBuffer();
    }
}


void Crane::sendParams()
{
    // send dimension params (and create laser object in controler)
    mParams.mHoriz.send(mLine->eth(), index(), Cmd::CraneLaserH, Cmd::CraneSwitchesCountH, Cmd::CraneSwitchH, Cmd::CraneDistSlowH, Cmd::CraneDistStopH, Cmd::CraneAdaptiveH, Cmd::CraneSpeedH, Cmd::CraneSimHA, Cmd::CraneSimHF );
    mParams.mVert.send( mLine->eth(), index(), Cmd::CraneLaserV, Cmd::CraneSwitchesCountV, Cmd::CraneSwitchV, Cmd::CraneDistSlowV, Cmd::CraneDistStopV, Cmd::CraneAdaptiveV, Cmd::CraneSpeedV, Cmd::CraneSimVA, Cmd::CraneSimVF);

    mLine->eth()->sendFloat(Cmd::CraneMinH, mParams.mArea.left(), index());
    mLine->eth()->sendFloat(Cmd::CraneMaxH, mParams.mArea.right(), index());
    mLine->eth()->sendFloat(Cmd::CraneMinV, mParams.mArea.top(), index());
    mLine->eth()->sendFloat(Cmd::CraneMaxV, mParams.mArea.bottom(), index());

    mLine->eth()->sendFloat(Cmd::CraneWidth, mParams.mWidth, index());

    // secondary laser options
    mLine->eth()->sendBool(Cmd::CraneIsPrimary, mParams.mHoriz.mLaser.mIsPrimary, index());
    mLine->eth()->sendBool(Cmd::CraneIsOposite, mParams.mHoriz.mLaser.mIsOposite, index());
    mLine->eth()->sendFloat(Cmd::CraneDistP, mParams.mHoriz.mLaser.mDistP, index());
    mLine->eth()->sendFloat(Cmd::CraneDistS, mParams.mHoriz.mLaser.mDistS, index());
    mLine->eth()->sendFloat(Cmd::CraneCorrection, mParams.mHoriz.mLaser.mCorrection, index());

    // send control pins
    mLine->eth()->setByte(0, (uint8_t)Cmd::CraneDrivers );
    mLine->eth()->setByte(1, index());
    mLine->eth()->setByte(2, (uint8_t)mParams.mPinDriverMinusH);
    mLine->eth()->setByte(3, (uint8_t)mParams.mPinDriverPlusH);
    mLine->eth()->setByte(4, (uint8_t)mParams.mPinDriverMinusV);
    mLine->eth()->setByte(5, (uint8_t)mParams.mPinDriverPlusV);
    mLine->eth()->setByte(6, (uint8_t)mParams.mPinDriverSlow);
    mLine->eth()->sendBuffer();
}

void Crane::onConnected()
{
    onCollisionLeft(false);
    onCollisionRight(false);
}


QString Crane::formatDistance(float dist)
{
    float p;
    QString add;
    if( dist < 1000.0f )
    {
        p = dist * 0.1f ;
        add = "см";
    }else
    {
        p = dist * 0.001f;
        add = "м";
    }

    return QString("%1 %2").arg(p, 0, 'g', 2, '0').arg(add);
}

void Crane::showAreaStart(bool is, bool isBlinking )
{
    if( !isBlinking && mAreaStartBlinkTime ) {
        return;
    }

	if( is )
	{
		mAreaStart->show();
		mAreaStartText->show();
	}else
	{
		mAreaStart->hide();
		mAreaStartText->hide();
	}
}


void Crane::showDirAnim(bool isHoriz, int dir)
{
    if( dir ) {
        updateDirAnimPos();
    }

    DirAnim* anim = isHoriz ? mDirAnimH : mDirAnimV;
    anim->setDir(dir);
}

void Crane::blinkAreaStart(uint msec)
{
    showAreaStart(true);
    mAreaStartBlink = true;

    if( !msec)
    {
        mAreaStartBlinkTime = 0;
        return;
    }

    mAreaStartBlinkTime = gLog.msecReal() + CRANE_AREA_START_BLINK_INTERVAL;
    mAreaStartBlinkDuration = gLog.msecReal() + msec;
}

void Crane::showInMM(bool is)
{
    mShowInMM = is;
}

void Crane::goFast(bool is)
{
    mLine->eth()->sendBool(Cmd::CraneMoveFast, is, index());
}

void Crane::setFast(bool is)
{
    mLine->eth()->sendBool(Cmd::CraneSetFast, is, index());
}

QRectF Crane::Params::areaStart()
{
    // return QRectF(0, 0, 23000, 1000);
    float left = mArea.left();
    float top = mLoadV;
    float w = mArea.right()-mArea.left();
    float h = mEmptyV - mLoadV;
    return QRectF( left, top, w, h );
    // return QRectF( 400, 0, 23600, 1100 );
}



float Crane::calculateTimeH(float pos1, float pos2)
{
    return mParams.mHoriz.calculateTime(pos1, pos2);
}

float Crane::calculateTimeV(float pos1, float pos2)
{
    return mParams.mVert.calculateTime(pos1, pos2);
}


float Crane::calculateTime(const Crane::Path &path)
{
    /*
    float t = 0.0f;
    foreach( const PathNode& n, path) {

    }
    */

    return 0.0f;
}

void Crane::save(QByteArray &ba)
{
    // DO NOT SAVE TASKS!!!
    /*
    // Save tasks
    quint8 tc = mTasks.size();
    BYTE_ARRAY_APPEND(ba, tc);

    foreach( Task t,  mTasks ) {
        t.save(ba);
    }
    */

    PackageHolder::save(ba);
}

Recipe *Crane::load(QByteArray &ba, int &pos)
{
    taskCancelAll();

    // TASK MUST NOT BE SAVED !!
    /*
    // Load tasks
    quint8 tc;
    BYTE_ARRAY_READ(ba, tc, pos);
    for( quint8 ti = 0; ti < tc; ti ++ ) {
        Task t;
        t.load(ba, pos, mLine);
        mTasks.append(t);
    }

    if( mTasks.size()) {
        mTasksIt = mTasks.begin();
        mCurrentTask = *mTasksIt;
    }

    */
    return PackageHolder::load(ba, pos);
}



bool Crane::checkAreaStart()
{
    return isEmpty() ? mPosition.y() <= mParams.mEmptyV :
                      mPosition.y() <= mParams.mLoadV;
}

Crane *Crane::craneCollisionLeft()
{
    return mIsCollisionLeft ? mLine->crane(index() - 1) : nullptr;
}

Crane *Crane::craneCollisionRight()
{
    return mIsCollisionRight ? mLine->crane(index() + 1) : nullptr;
}


    bool Crane::attach(Package* p)
    {
    if( mPackage || !p )
    return false;

                                     mPackage = p;
                                                                    mPackage->setRotation(0);
    mPackage->setCrane(craneIndex());

	updateVisuals();

    return true;
}

bool Crane::detach()
{
	if( !mPackage )
		return false;
	mPackage = nullptr;
	return true;
}

QPointF Crane::posHook()
{
	return QPointF( mCraneHook->pos().x() + mCraneHook->center().x(), mCraneHook->pos().y() + mCraneHook->rect().height() );
}

QRectF Crane::rect()
{
	QRectF r = mCraneHook->rect();
	r.moveTo(mCraneHook->pos());
	return r;
}

float Crane::len()
{
    return mCraneHook->rect().bottom();
}

void Crane::updateDirAnimPos()
{
    if( mDirAnimH )
    {
        float h = rect().height() - mDirAnimH->height() * 0.5f;
        if( mDirAnimH->dir() > 0 )
            mDirAnimH->setPos(pos().x() + rect().width() * 0.6f, h);
        else
            mDirAnimH->setPos(pos().x() - rect().width() * 0.6f - mDirAnimH->width(), h);
    }

    if( mDirAnimV )
    {
        mDirAnimV->setPos(pos().x(), mCraneHook->pos().y() + mCraneHook->rect().height());
    }
}

void Crane::updateVisuals()
{
	QRectF r = mCrane->rect();
	r.moveTo(mCrane->pos());
	updateSelectionRect(r);

	mMarkerPos = QPointF( pos() + QPointF(0, len()) );

	if( mPackage)
	{
		QPointF p = posHook();
        float y = p.y() + mPackage->hookHeight();
        if( mCurrentTask.isValid() && mCurrentTask.pool() ) {
            float poolY = mCurrentTask.pool()->center().y() + mCurrentTask.pool()->offsetV();
            if( y > poolY ) {
                y = poolY;
            }
        }

        p.setY( y );
		mPackage->setPos(p);
	}

    if( isPath() && mPathIt != mPath.end() )
	{
        QLineF line = mPathIt->line->line();
        QPointF pt = line.p2();

        // update position of the second point
        // depending on is horizontal or verical line
        if( mPathIt->isH)
            pt.setY(mMarkerPos.y());
        else
            pt.setX(mMarkerPos.x());

        mPathIt->line->setLine( QLineF(mMarkerPos, pt) );
        mPathIt->line->setPen( VISUAL_PEN_PATH );

        std::list<PathNode>::iterator nextIt = mPathIt;
        nextIt ++;

        if( nextIt != mPath.end())
            nextIt->line->setLine( QLineF(pt, nextIt->line->line().p2()) );
	}


	if( mVisualStatus )
	{
		float sw = mVisualStatus->rect().width();
		mVisualStatus->setPos( QPointF(mCrane->pos().x() + (mCrane->rect().width() - sw) * 0.5f, mCrane->pos().y() + 5 ) );
	}


	if( mVisualArrowH )
    {
        QString posStr = mShowInMM ? QString("%1").arg((int)pos().x()) : formatDistance( pos().x() );

        if( (uchar)0 == index() )
            mVisualArrowH->update( QPoint(0, 100), pos().x() - rect().width() * 0.6f, posStr );
		else
            mVisualArrowH->update( QPoint(pos().x() + rect().width()*0.6f, 100), mParams.mArea.right() - pos().x() - rect().width() * 0.5f, posStr);
	}

	if( mVisualArrowV )
	{
        QString posStr = mShowInMM ? QString("%1").arg((int)pos().y()) : formatDistance( pos().y() );
        mVisualArrowV->update( QPointF(pos().x(), 200), pos().y() + rect().height() - 680, posStr );
	}

    updateDirAnimPos();

	mNameText->setRotation(90);
    mNameText->setPos(mCrane->pos() + QPointF(100, 200));



    // Progress
    QPointF vp = QPointF(mCraneHook->pos().x() + mCraneHook->rect().width() * 0.5f, mCraneHook->pos().y() + len() - VISUAL_PROGRESS_RADIUS*6);
    if( mVisualProgress->isVisible() ) {

        mVisualProgress->setPos( vp );
        qreal offsX = mVisualProgressTxt->rect().width() * 0.5;
        qreal offsY = mVisualProgressTxt->rect().height() + VISUAL_PROGRESS_RADIUS * 1.3;
        QPointF vpt = QPointF(vp.x() - offsX, vp.y() - offsY );
        mVisualProgressTxt->setPos( vpt );
    }

    // Escape icon
    if( mEscape->isVisible() ) {
        QRectF re = mEscape->rect();
        QPointF vpe = vp - QPointF( re.width() * 0.5f, re.height() * 0.5f );
        mEscape->setPos( vpe );
    }

    // Escape icon
    if( mWaitTask->isVisible() ) {
        QRectF wtr = mWaitTask->rect();
        QPointF wtp = QPointF( vp.x() - 0.5f * wtr.width(), vp.y() + wtr.height() );
        mWaitTask->setPos( wtp );
    }

    // update area blinkin
    if( mAreaStartBlinkTime && gLog.msecReal() > mAreaStartBlinkTime)
    {
        mAreaStartBlink = !mAreaStartBlink;
        mAreaStartBlinkTime = gLog.msecReal() + CRANE_AREA_START_BLINK_INTERVAL;
        showAreaStart(mAreaStartBlink, true);
        if( gLog.msecReal() > mAreaStartBlinkDuration)
        {
            mAreaStartBlinkTime = 0;
            showAreaStart(true);
        }
    }

    if( mWaitLeft ) {
        mWaitLeft->setPos(QPointF(mCrane->pos().x() - mWaitLeft->rect().width(), mCrane->pos().y()));
    }

    if( mWaitRight ) {
        mWaitRight->setPos(QPointF(mCrane->pos().x() + mParams.mWidth, mCrane->pos().y()));
    }

}

void Crane::setVisualX(float x)
{
	mPosition.setX(x);

	QPointF p = QPointF(x - mCrane->rect().width() * 0.5f, mCrane->pos().y());
	mCrane->setPos(p);
	mCraneHook->setPos( QPointF(p.x(), mCraneHook->pos().y()) );
	updateVisuals();
}

void Crane::setVisualY(float y)
{
	mPosition.setY(y);

	QPointF p = QPointF(mCrane->pos().x(), mCrane->pos().y() + y);
	mCraneHook->setPos(p);
	updateVisuals();
}

//////////////////////////////////////////////////////////////////////////////////////////
/// Path functions
//////////////////////////////////////////////////////////////////////////////////////////
void Crane::pathClear()
{
	foreach (PathNode n, mPath)	{
		delete n.line;
	}

	mPath.clear();
    mPathIt = mPath.end();
	mIsPathFinished = true;

	mVisualProgress->hide();
    mVisualProgressTxt->hide();

    mCraneEscape = nullptr;
    mCraneEscapeTaskId = 0;

    clearEscape();

    stop();
}

void Crane::pathGotoH(TASK_ID task_id, float p, bool isInterruptable, uint msec)
{
	PathNode node;
	node.isH = true;
    node.isInterruptable = isInterruptable;
	node.msec = msec;
	node.pos = p;
    node.taskId = task_id;

    if( !isPath() )
    {
        qDebug() << "GotoH ===> ";
        mLastGotoPt = mMarkerPos;
    }

	node.line = mScene->addLine( QLineF(mLastGotoPt, QPointF(p, mLastGotoPt.y())), VISUAL_PEN_PATH );
	node.line->setZValue(5);
    mPath.push_back(node);

    mLastGotoPt.setX(p);

    qDebug() << "GotoH " << mLastGotoPt.x() << "," << mLastGotoPt.y();
}

void Crane::pathEscapeH(float p)
{
    PathNode node;
    node.isH = true;
    node.pos = p;
    node.isEscape = true;
    node.taskId = TASK_ID_ESCAPE;

    qDebug() << "EscapeH ===> ";

    node.line = mScene->addLine( QLineF(mLastGotoPt, QPointF(p, mLastGotoPt.y())), VISUAL_PEN_PATH );
    node.line->setZValue(5);
    mLastGotoPt.setX(p);

    mPath.push_front(node);
    mPathIt = mPath.begin();

    mLine->eth()->sendFloat( Cmd::CraneGotoH, node.pos, index());
}

void Crane::pathGotoV(TASK_ID task_id, float p, Pool* pool, bool isPick, uint msec)
{
	PathNode node;
	node.isH = false;
	node.msec = msec;
	node.pos = p;
	node.pool = pool;
	node.isPick = isPick;
    node.taskId = task_id;

    if( !isPath() )
    {
        qDebug() << "GotoV ===> ";
        mLastGotoPt = mMarkerPos;
    }

	float pathY = len() + p;
	node.line = mScene->addLine( QLineF(mLastGotoPt, QPointF(mLastGotoPt.x(), pathY)), VISUAL_PEN_PATH );
	node.line->setZValue(5);
    mPath.push_back(node);

    mLastGotoPt.setY(pathY);

    qDebug() << "GotoV " << mLastGotoPt.x() << "," << mLastGotoPt.y();
}

//////////////////////////////////////////////////////////////////////////////////////////
/// Path update (node) functions
//////////////////////////////////////////////////////////////////////////////////////////


// called when when crane arrived on destination (horizontal or vertical) position
// and returns true if switched to the next node
bool Crane::onPathNode(bool isH, uint msec)
{
    if( !isPath() ) {
		return false;
    }

    PathNode& node = *mPathIt;
    if(node.isH != isH){
		// ups! recieved signal is not for us...
		return false;
    }

	// if there is no delay on this position
	// move to next
    if( !node.msec && !node.isEscape )
	{
        nextNode();
		return true;
	}

    // if there is waiting
    if( node.msec ) {
        // for drop-pick
        decidePickDrop(false);

        // store when it started waiting
        node.when = msec;
    }

	return false;
}

// msec is miliseconds since starting of the program
void Crane::pathUpdate(ulong msec)
{
    if( !mPath.size() )
		return;

    if( mPathIt != mPath.begin() )
    {
        mPathIt = mPath.begin();
        decidePickDrop(true);
    }

    // check for waiting task
    bool isWatingFinished = false;
    if( !updateWaitingTask(isWatingFinished) ) {
        return;
    }

    if( isWatingFinished ) {
        nextNode();
    }

    PathNode& node = *mPathIt;
    if( mIsPathFinished )
    {
        // if path is finished
        // crane is stopped, so it must started again
        mIsPathFinished = false;
        mLine->eth()->sendFloat( node.isH ? Cmd::CraneGotoH : Cmd::CraneGotoV, node.pos, index());
        return;
    }

    // check for waiting node
    if( node.when )
    {
        if( msec <= (node.when + node.msec) ) {
            // show progress of waiting
            ulong msecCurrent = msec-node.when;
            float progress = (float)msecCurrent / (float)node.msec;
            setVisualProgress( progress, QString("%1/%2").arg(msecCurrent/1000).arg(node.msec/1000) );
        } else {
            nextNode(); // if delay expired - move to next path node
        }
    }

    // check for waiting for other crane (while in escape mode)
    if( node.isEscape ) {

        updateEscape();

        if( !isEscaping() ) {
            nextNode(); // proceed
        }
    }
}

// switch to next movement node
// return true if path is finished
bool Crane::nextNode()
{
/*
    bool isWaitingFinished;
    if( !updateWaitingTask(isWaitingFinished) ) {
        return false;
    }
*/
    decidePickDrop(false);

	// remove visual path line
    delete mPathIt->line;

    mPathIt = mPath.erase(mPathIt);

	// if there is no path nodes left - clear the path
    if(mPathIt == mPath.end())
	{
		mIsPathFinished = true;
		mVisualStatus->hide();
		return true;
	}

    const PathNode& node = *mPathIt;

    decidePickDrop(true);

    // send to controller where to move
    mLine->eth()->sendFloat( node.isH ? Cmd::CraneGotoH : Cmd::CraneGotoV, node.pos, index());

	return false;
}

void Crane::decidePickDrop(bool isStartingNode)
{
    PathNode& node = *mPathIt;
    // drop package
    if(!node.pool || node.isH )
        return;

    if( !node.isPick && !isStartingNode )
    {
        node.pool->dropPackage(mPackage, 0, !node.msec );
        detach();
        node.pool = nullptr;
    }else
    if( node.isPick )
    {
        attach( node.pool->pickPackage(craneIndex()) );
        node.pool = nullptr;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////
/// Tash related functions
//////////////////////////////////////////////////////////////////////////////////////////

TASK_ID Crane::pathCurrentNodeTaskId()
{
    if( !isPathOk() ) {
        return TASK_ID_NONE;
    }

    PathNode& node = *mPathIt;
    return node.taskId;
}

bool Crane::taskNew(bool isWait, Task::Type t, Pool* p, uint msec1, uint msec2)
{
    bool isPackageBefore;

    if( !canReachPool(p->index()) ){
        gLog.error( QString( QObject::tr("Selected crane %1 cannot access this pool!" )).arg(index()+1), true);
        return false;
    }

    if( mTasks.size() )
        isPackageBefore = mTasks.back().isPackageAfter();
    else
    if( mCurrentTask.isValid() )
        isPackageBefore = mCurrentTask.isPackageAfter();
    else
        isPackageBefore = isFull();

    if( p && p->isBlocked() ) {
        gLog.error(TR("Selected pool is blocked!"), true);
        return false;
    }

    if( !Task::isCompatible(t, isPackageBefore)) {
        gLog.error(TR("This task is incompatible!"), true);
        return false;
    }

    Task task(isWait, t, this, p, isPackageBefore, msec1, msec2);
    mTasks.push_back(task);

	// update tasks in ui
	gLog.taskAdd( (uint8_t) index(), &task);

	// start
    if( 1 == mTasks.size() )
        mTasksIt = mTasks.begin();

    return true;
}

Task::Status Crane::taskNext()
{
	// unlock pool when task has finished
	if( mCurrentTask.isValid() && mCurrentTask.pool()->isLocked() && mCurrentTask.pool()->isLockedByCrane(this) )
		mCurrentTask.pool()->unlock(this);

    // hide wait_on blink
    if( mCurrentTask.isWait() ) {
        mWaitTask->hide();
    }

	if( mTasks.end() == mTasksIt )
	{
        gLog.taskEnd((uint8_t)index(), &mCurrentTask);

		// clear current task
		mCurrentTask = Task();
		gLog.taskNew((uint8_t)index(), &mCurrentTask);
		return Task::Status::NoTask;
	}

	// get next task
	mCurrentTask = *mTasksIt;

	// remove current task
	mTasksIt = mTasks.erase(mTasksIt);

	// update tasks in ui
	gLog.taskNew((uint8_t) index(), &mCurrentTask);

	// begin working
	const Task::Status status = mCurrentTask.work(mTaskLast);

	// check for errors and eventualy build a crane's path
    if( Task::Status::Working == status)
	{
        // lock pool
        if( mCurrentTask.isWait() ) {
            // if task is waiting
            // lock pool when path it starting
            mWaitTask->show();
        }else {
            // lock pool
            mCurrentTask.pool()->lock(this);
        }

		setVisualStatus(mCurrentTask.makeInfo(true)); // show task on the crane
	}
	else
		setVisualStatus(); // hide task info


	return status;
}

void Crane::stop()
{
    mLine->eth()->sendCmd(Cmd::CraneStop, index());
}

void Crane::stopNow()
{
    mLine->eth()->sendCmd(Cmd::CraneStopNow, index());
}

void Crane::taskCancelCurrent(bool isWarning)
{
    stop();
	pathClear();

    mWaitTask->hide();

    if( mCurrentTask.isValid() ) {
        if( isWarning  )
        {
            gLog.warning(QString("Task '%1' canceled").arg(mCurrentTask.makeInfo()));
            mCurrentTask = Task();
        }
    }
}

void Crane::taskCancelAll()
{
    taskCancelCurrent();
	mTasks.clear();
	mTasksIt = mTasks.end();
}

bool Crane::taskPick(bool isWait, Pool *p, uint msec)
{
    return taskNew(isWait, Task::Type::Pick, p, msec);
}


bool Crane::taskDrop(bool isWait,Pool *p)
{
    return taskNew(isWait, Task::Type::Drop, p);
}

bool Crane::isFullAtLastTask()
{
    return mTasks.size() ? mTasks.back().isPackageAfter() : isFull();
}

bool Crane::isReachable(Pool *p)
{
    return mParams.mArea.contains(p->rect());
}

bool Crane::isOutOfArea(Pool *p)
{
    return !mParams.mArea.intersects(p->rect());
}

bool Crane::tasksAvailable()
{
    return mTasks.size() > 0;
}

bool Crane::tasksCount()
{
    return mTasks.size();
}

QVector<Task> Crane::tasksAll()
{
	QVector<Task> all;
    all.reserve(mTasks.size());

	foreach (Task t, mTasks)
		all.append(t);

    return all;
}

void Crane::gotoInitial(Pool *nearbyPool)
{
    if( isEmpty())
    {
        if( pos().y() > params().mEmptyV)
        {

            if( pos().x() > nearbyPool->pos().x() )
                pathGotoH(TASK_ID_INIT, nearbyPool->pos().x() + params().mApprH);
            else
                pathGotoH(TASK_ID_INIT, nearbyPool->pos().x() - params().mApprH);
        }

        pathGotoV(TASK_ID_INIT, params().mLoadV - 10);
    }else
    {
        pathGotoV(TASK_ID_INIT, params().mLoadV - 10);
    }

    mTaskLast = Task();
}

void Crane::copyFrom(Crane *c)
{
    mParams = c->mParams;
    setVisualX( c->pos().x() + 1.5f * mParams.mWidth );
}

void Crane::onCollisionLeft(bool is)
{
    qDebug() << QString("Colllsion Left %1").arg(is ? "Yes" : "No");
    mIsCollisionLeft = is;
    mWaitLeft->show(is);
}

void Crane::onCollisionRight(bool is)
{
    qDebug() << QString("Colllsion Right %1").arg(is ? "Yes" : "No");
    mIsCollisionRight = is;
    mWaitRight->show(is);
}

float Crane::calculateSaveDistance(Crane *fromCrane, float craneMinDist)
{
    return 0.5f * width() + 0.5f * fromCrane->width() + craneMinDist;
}

////////////////////////////////////////////////////////////////////////////////////
// Escape from other crane
////////////////////////////////////////////////////////////////////////////////////

// Retreat from other busy crane
bool Crane::escapeFrom(Crane *c, float minDistOk)
{
    // do not escape from escaping crane
    if( c->isEscaping() && c->escapeCrane() == c ){
        return true;
    }

    Task t = c->currentTask();
    float endX;

    // find Horizontal endpoint of the crane
    // or return false if there is no way
    if( t.isValid() && t.pool() ) {
        endX = t.pool()->pos().x();
    }else {
        if( c->isBusy() && c->mPathIt->isH ) {
            endX = c->mPathIt->pos;
        }else {
            return false;
        }
    }

    mCraneEscape = c;
    mCraneEscapeTaskId = t.id();

    float safeDist = calculateSaveDistance(c, minDistOk * 1.2f );
    endX += (index() < c->index()) ? -safeDist : safeDist;
    pathEscapeH(endX);

    // forget last pool
    mTaskLast.clearPool();

    // show escape sign
    mEscape->show();

    return true;
}

void Crane::updateEscape()
{
    if( mCraneEscape ) {
        Task t = mCraneEscape->currentTask();
        if( !mCraneEscape->isBusy() ||
            !t.isValid() ||
            t.id() != mCraneEscapeTaskId ) {
            clearEscape();
        }
    }
}

void Crane::clearEscape()
{
    mCraneEscape = nullptr;
    mCraneEscapeTaskId = 0;
    mEscape->hide();
}

////////////////////////////////////////////////////////////////////////////////////
// Waiting for pool to be free, or a package to arrive
////////////////////////////////////////////////////////////////////////////////////

// Check if the crane is stil waiting for the pool to be ready
// and returs true if there is already
bool Crane::updateWaitingTask(bool& waitingFinished)
{
    waitingFinished = false;

    if( mCurrentTask.isValid() && mCurrentTask.isWait() && pathCurrentNodeTaskId() == mCurrentTask.id() ) {
        switch( mCurrentTask.type() ) {
        case Task::Type::Drop:
        case Task::Type::Dropick:
            waitingFinished = mCurrentTask.pool()->isFree();
            break;
        case Task::Type::Pick:
            waitingFinished = !mCurrentTask.pool()->isEmpty() && !mCurrentTask.pool()->isLockedOrBlocked();
            break;
         default: break;
         }

        if( !waitingFinished) {
            return false;
        }

        mCurrentTask.waitFinished();
        mWaitTask->hide();
    }

    return true;
}

bool Crane::isWaiting()
{
    return mCurrentTask.isValid() && mCurrentTask.isWait();
}



void Crane::saveSettings(QSettings &s)
{
    s.setValue( QString("crane%1/hmin").arg(index()), mParams.mArea.left());
    s.setValue( QString("crane%1/hmax").arg(index()), mParams.mArea.right());
    s.setValue( QString("crane%1/vmax").arg(index()), mParams.mArea.bottom());
    s.setValue( QString("crane%1/vmin").arg(index()), mParams.mArea.top());

    s.setValue( QString("crane%1/happr").arg(index()), (int)mParams.mApprH);
    s.setValue( QString("crane%1/width").arg(index()), (int)mParams.mWidth);
    s.setValue( QString("crane%1/vload").arg(index()), (int)mParams.mLoadV);
    s.setValue( QString("crane%1/vsqueez").arg(index()), (int)mParams.mSqueezV);
    s.setValue( QString("crane%1/vempty").arg(index()),(int)mParams.mEmptyV);
    s.setValue( QString("crane%1/vdrop").arg(index()), (int)mParams.mDropV);

    s.setValue( QString("crane%1/pmin").arg(index()), mParams.mPoolMin);
    s.setValue( QString("crane%1/pmax").arg(index()), mParams.mPoolMax);

    s.setValue( QString("crane%1/pinminh").arg(index()), mParams.mPinDriverMinusH);
    s.setValue( QString("crane%1/pinplush").arg(index()), mParams.mPinDriverPlusH);
    s.setValue( QString("crane%1/pinminv").arg(index()), mParams.mPinDriverMinusV);
    s.setValue( QString("crane%1/pinplusv").arg(index()), mParams.mPinDriverPlusV);
    s.setValue( QString("crane%1/pinslow").arg(index()), mParams.mPinDriverSlow);

    mParams.mHoriz.save( &s, QString("crane%1/horiz").arg(index()));
    mParams.mVert.save( &s, QString("crane%1/vert").arg(index()));
}

void Crane::loadSettings(QSettings &s)
{
    mParams.mArea.setLeft( s.value( QString("crane%1/hmin").arg(index())).toFloat() );
    mParams.mArea.setRight( s.value( QString("crane%1/hmax").arg(index())).toFloat() );
    mParams.mArea.setBottom( s.value( QString("crane%1/vmax").arg(index())).toFloat() );
    mParams.mArea.setTop( s.value( QString("crane%1/vmin").arg(index())).toFloat() );

    mParams.mLoadV =  s.value(QString( "crane%1/vload").arg(index())).toFloat();
    mParams.mSqueezV =  s.value(QString( "crane%1/vsqueez").arg(index())).toFloat();
    mParams.mEmptyV = s.value(QString( "crane%1/vempty").arg(index())).toFloat();
    mParams.mDropV = s.value(QString( "crane%1/vdrop").arg(index())).toFloat();
    mParams.mApprH = s.value( QString( "crane%1/happr").arg(index())).toFloat();
    mParams.mWidth = s.value( QString( "crane%1/width").arg(index())).toFloat();

    mParams.mPoolMin = s.value( QString( "crane%1/pmin").arg(index())).toFloat();
    mParams.mPoolMax = s.value( QString( "crane%1/pmax").arg(index())).toFloat();

    mParams.mHoriz.load( &s, QString( "crane%1/horiz").arg(index()));
    mParams.mVert.load( &s, QString( "crane%1/vert").arg(index()));

    mParams.mPinDriverMinusH =   (uint8_t)s.value( QString("crane%1/pinminh").arg( index())).toInt();
    mParams.mPinDriverPlusH =    (uint8_t)s.value( QString("crane%1/pinplush").arg(index())).toInt();
    mParams.mPinDriverMinusV =   (uint8_t)s.value( QString("crane%1/pinminv").arg( index())).toInt();
    mParams.mPinDriverPlusV =    (uint8_t)s.value( QString("crane%1/pinplusv").arg(index())).toInt();
    mParams.mPinDriverSlow =     (uint8_t)s.value( QString("crane%1/pinslow").arg( index())).toInt();
}
