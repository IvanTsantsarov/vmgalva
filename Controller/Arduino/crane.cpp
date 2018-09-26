#include "crane.h"
#include "laserDimetix.h"
#include "laserLidar.h"
#include "laserLase.h"
#include "laserSim.h"
#include "logger.h"
#include "relay.h"
#include "sensorproximity.h"
//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////

void Crane::Dim::decideRelays()
{
    /// here send start/stop commands to PWM trought relays
    switch(mDir)
    {
        case -1: mRelayDirPlus->off(); mRelayDirMin->on(); break;
        case  0: mRelayDirMin->off();  mRelayDirPlus->off(); break;
        case +1: mRelayDirMin->off();  mRelayDirPlus->on(); break;
    }
}

void Crane::Dim::setup(uint8_t pinDirMin, uint8_t pinDirPlus, uint8_t pinDirFast)
{
    mRelayDirMin = new Relay(pinDirMin);
    mRelayDirPlus = new Relay(pinDirPlus);
    mRelayDirFast = new Relay(pinDirFast);
}



bool Crane::Dim::move(float p)
{
    mDP = p;
    mDir =  p > mP ? 1 : -1;
    mIsManual = false;

    decideRelays();
    return true;
}

bool Crane::Dim::move(int dir)
{
    mDir = 0;
    if( dir )
        mDir = dir > 0 ? 1 : -1;
    mIsManual = true;

    decideRelays();
    return true;
}

bool Crane::Dim::stop()
{
    if( !isMoving() )
        return false;

    mDP = mP;
    mDir = 0;
    decideRelays();
    return true;
}

bool Crane::Dim::update()
{
    if( mIsManual )
        return false;

    if( mDir > 0)
    {
        if( mP >= mDP )
        {
            stop();
            return true;
        }
    }
    else
        if( mDir < 0)
        {
            if( mP <= mDP )
            {
                stop();
                return true;
            }
        }

    return false;
}

void Crane::Dim::goFast(bool is)
{
    mRelayDirFast->on(is);
}

void Crane::Dim::simulate(float speed)
{
    speed *= 0.01f;

    if( !mDir )
        return;

    if( mDir > 0)
    {
        if( mP < mMax )
            mP += mV * speed;
    }else
    {
        if( mP > mMin )
            mP -= mV * speed;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////

Crane::Crane(EtherPort* ether, uint8_t index, float h, float v) :
    mIndex(index),
    mH(h),
    mV(v)
{
    mLaserH = new LaserLase(0); //new LaserDimetix(0);
    mLaserV = new LaserSim(1);//new ;
    mEther = ether;
}

void Crane::setup(uint8_t pinLeft, uint8_t pinRight, uint8_t pinHFast, uint8_t pinUp, uint8_t pinDown, uint8_t pinVFast)
{
    mLaserH->setup();
    mH.setup(pinLeft, pinRight, pinHFast);
    mV.setup(pinUp, pinDown, pinVFast);
}

void Crane::moveH(int dir)
{
    mOper = Operation::MoveH;
    mOperDir = dir;
    mOperTimeout = millis() + CRANE_OPERATION_HORIZ_TIMEOUT;
}

void Crane::moveV(int dir)
{
    mOper = Operation::MoveV;
    mOperDir = dir;
    mOperTimeout = millis() + CRANE_OPERATION_VERT_TIMEOUT;
}

void Crane::gotoH(float h)
{
    mOper = Operation::GotoH;
    mOperDst = h;
    mOperTimeout = millis() + CRANE_OPERATION_HORIZ_TIMEOUT;
}

void Crane::gotoV(float v)
{
    mOper = Operation::GotoV;
    mOperDst = v;
    mOperTimeout = millis() + CRANE_OPERATION_VERT_TIMEOUT;
}

void Crane::stop()
{
    if( mH.stop() && !mH.isManual() )
        mEther->sendCmd(Cmd::CraneArrivedH, mIndex);

	if( mV.stop() && !mV.isManual() )
          mEther->sendCmd(Cmd::CraneArrivedV, mIndex);
}

void Crane::update(bool isSimulation, float simSpeed)
{
    if( mLaserH )
	{
        // notify controller for laser error
        if( !mLaserH->update() && !mLaserH->isOk() )
        {
            mEther->sendError(mLaserH->error(), mIndex, mLaserH->subError(), mLaserH->type() );
            gLog.error( String("LaserH: ") + String(static_cast<uint16_t>(mLaserH->error())) );
        }else
        if( Operation::GotoH == mOper || Operation::MoveH == mOper )
        {
            // if there is an hozontal movement operation administered
            // check for laser signal
            if( !mLaserH->isRuning() )
            {
                // if there is no signal from the laser
                // trow an error end return from procedure
                if( millis() > mOperTimeout )
                {
                    mEther->sendError(Err::LaserNoSignal, mIndex, (int)Err::CraneOpTimeout, mLaserH->type() );
                    gLog.error( String("LaserH: ") + String(errString(Err::LaserNoSignal)) );
                    return;
                }

                // send to laser a start signal
                // again and again
                mLaserH->start();
            }else
            if( !mOperStarted )
            {
                // if the laser is running, but the operation is not started
                // start it
                if( Operation::GotoH == mOper )
                    gotoH(mOperDst);
                else
                if( Operation::MoveH == mOper )
                    moveH(mOperDir);

                mOperStarted = true;
            }
        }
	}


    if( mLaserV && !mLaserV->update() )
	{
//		if( !mLaserV->isOk())
//			gLog.error( String("Crane ") + mIndex + " Vertical laser:" + mLaserV->errorString() );
	}


    if( isSimulation )
    {
        mH.simulate(simSpeed);
        mV.simulate(simSpeed);
    }
    else
    {
        mH.set(mLaserH->distance());
        mV.set(mLaserV->distance());
    }

    bool isUpdateH = mH.update();
    bool isUpdateV = mV.update();


    if( isUpdateH ||  isUpdateV )
    {
        mOper = Operation::None;
        mOperStarted = false;

        if( isUpdateH )
            mEther->sendCmd(Cmd::CraneArrivedH, mIndex);

        if( isUpdateV )
            mEther->sendCmd(Cmd::CraneArrivedV, mIndex);
    }
}


