#include "crane.h"
#include "laserDimetix.h"
#include "laserLidar.h"
#include "laserLase.h"
#include "laserSim.h"
#include "logger.h"
//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////

void Crane::Dim::move(float p)
{
    /// TODO: here send start command to PWM

    mDP = p;
    mDir =  p > mP ? 1 : -1;
    mIsManual = false;
}

void Crane::Dim::move(int dir)
{
    /// TODO: here send start command to PWM

    mDir = 0;
    if( dir )
        mDir = dir > 0 ? 1 : -1;
    mIsManual = true;
}

bool Crane::Dim::stop()
{
    if( !isMoving() )
        return false;

    /// TODO: here send stop command to PWM
    mDP = mP;
    mDir = 0;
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

void Crane::Dim::simulate(float speed)
{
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
    mIndex(index), mH(h), mV(v)
{
    mLaserH = new LaserLase(0); //new LaserDimetix(0);
    mLaserV = new LaserSim(1);//new ;
    mEther = ether;
}

void Crane::setup()
{
    mLaserH->setup();
}

void Crane::stop(EtherPort* ether)
{
	if( mH.stop() && !mH.isManual() )
		ether->sendCmd(Cmd::CraneArrivedH, mIndex);

	if( mV.stop() && !mV.isManual() )
		ether->sendCmd(Cmd::CraneArrivedV, mIndex);
}

void Crane::update(bool isSimulation, float simSpeed)
{

	if( !mLaserH->update() )
	{
		if( !mLaserH->isOk())
        {
            mEther->sendError(mLaserH->error(), mIndex, mLaserH->subError(), mLaserH->type() );
            gLog.error( String("LaserH: ") + String(static_cast<uint16_t>(mLaserH->error())) );
        }
	}


	if( !mLaserV->update() )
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


    if( mH.update() )
        mEther->sendCmd(Cmd::CraneArrivedH, mIndex);

    if( mV.update() )
        mEther->sendCmd(Cmd::CraneArrivedV, mIndex);

}


