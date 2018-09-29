#include "crane.h"
#include "logger.h"
#include "relay.h"
#include "tswitch.h"
#include "sensorproximity.h"

#include "laserDimetix.h"
#include "laserLidar.h"
#include "laserLase.h"
#include "laserSim.h"

//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////

void Crane::Dim::decideRelays()
{
    /// here send start/stop commands to PWM trought relays
    switch(mDir)
    {
        case -1: mDriverDirPlus->off(); mDriverDirMin->on(); break;
        case  0: mDriverDirMin->off();  mDriverDirPlus->off(); break;
        case +1: mDriverDirMin->off();  mDriverDirPlus->on(); break;
    }
}

void Crane::Dim::setupDriver(uint8_t relayDirMin, uint8_t relayDirPlus, uint8_t relayDirSlow)
{
    mDriverDirMin = new Relay(relayDirMin);
    mDriverDirPlus = new Relay(relayDirPlus);
    mDriverDirSlow = new Relay(relayDirSlow);
}

void Crane::Dim::setupSwitches(uint16_t count)
{
    mSwitches = new TSwitch* [count];
    mSwitchesCount = count;
}

void Crane::Dim::setupSwitch(uint8_t inputPin, bool normalOn, float value)
{
    mSwitches[mSwitchSetupIndex++] = new TSwitch(inputPin, normalOn, value);
}

bool Crane::Dim::setupLaser(Device::Type type)
{
    if( mLaser )
        delete mLaser;

    switch(type)
    {
    case Device::Type::LidarTF: mLaser = new LaserLidar; break;
    case Device::Type::DimetixDLS: mLaser = new LaserDimetix; break;
    case Device::Type::LaseELD_P: mLaser = new LaserLase; break;
    default: return false;
    }

    if( !mLaser->setup() )
        mEther->sendError(Err::LaserNoSignal, mLaser->id(), 0, mLaser->type() );

    return true;
}



bool Crane::Dim::move(float p)
{
    mDP = p;
    mDir =  p > mP ? 1 : -1;
    mIsManual = false;

    decideRelays();

    // try to find closest t-switch
    if( mSwitches && nullptr == mLaser)
    {
        float minDist = -1.0f;
        mSwitchIndex = -1;
        for( int i = 0; i < mSwitchesCount; i ++)
        {
            float dist = p - sw(i)->value();
            if( dist < 0.0f) dist = -dist;
            if( minDist > dist)
            {
                minDist = dist;
                mSwitchIndex = i;
            }
        }
    }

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

void Crane::Dim::slowdown()
{
    mDriverDirSlow->on();
}

bool Crane::Dim::stop()
{
    if( !isMoving() )
        return false;

    if( mLaser )
        mLaser->stop();

    mDP = mP;
    mDir = 0;
    mSwitchIndex = -1;

    decideRelays();
    mDriverDirSlow->off();
    return true;
}

bool Crane::Dim::update()
{
    if( 0 != mDir )
    {
        if( mLaser && !mLaser->isRuning() )
        {
            mLaser->start();
            return false;
        }
    }

    if( mIsManual )
    {
        if( mSwitches )
        {
            // min max protection
            if( swFirst()->triggered() || swLast()->triggered() )
                stop();
        }
        return false;
    }

    // if its working on T-Switches and the switch if off
    // then it's arrived
    if( mSwitchIndex >= 0 && sw(mSwitchIndex)->triggered())
    {
        stop();
        return true;
    }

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

float Crane::Dim::measure()
{
    if( mLaser && laser()->measure())
        return laser()->distance();

    return 0.0f;
}

TSwitch *Crane::Dim::sw(uint16_t index)
{
    if( nullptr == mSwitches )
    {
        gLog.warning( F("Switches array not created! ") );
        mEther->sendError(Err::SwitchNull, mCraneIndex, index, Device::Type::TSwitch);
        return nullptr;
    }

    if( index >= mSwitchesCount )
    {
        gLog.warning( String(F("Requested index of switch outside of the bounds! ")) + String(index, DEC) );
        mEther->sendError(Err::SwitchNull, mCraneIndex, index, Device::Type::TSwitch);
        return nullptr;
    }

    if( nullptr == mSwitches[index])
    {
        gLog.warning( String(F("Requested index of switch not created!! ")) + String(index, DEC) );
        mEther->sendError(Err::SwitchNull, mCraneIndex, index, Device::Type::TSwitch);
        return nullptr;
    }

    return mSwitches[index];
}

TSwitch *Crane::Dim::swFirst()
{
    return sw(0);
}

TSwitch *Crane::Dim::swLast()
{
    return sw(mSwitchesCount-1);
}

//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////

Crane::Crane(EtherPort* ether, uint8_t index, float h, float v) :
    mIndex(index),
    mH(ether, h),
    mV(ether, v)
{
    mEther = ether;
}


void Crane::stop()
{
    if( mH.stop() && !mH.isManual() )
    {
        mEther->sendCmd(Cmd::CraneArrivedH, mIndex);
    }

	if( mV.stop() && !mV.isManual() )
    {
          mEther->sendCmd(Cmd::CraneArrivedV, mIndex);
    }
}


void Crane::update(bool isSimulation, float simSpeed)
{
    if( isSimulation )
    {
        mH.simulate(simSpeed);
        mV.simulate(simSpeed);
    }else
    {
        if( mH.update() )
            mEther->sendCmd(Cmd::CraneArrivedH, mIndex);
        if( mV.update() )
            mEther->sendCmd(Cmd::CraneArrivedV, mIndex);
    }
}

float Crane::measureH()
{
    return mH.measure();
}

