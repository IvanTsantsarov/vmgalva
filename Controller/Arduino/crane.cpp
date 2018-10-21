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


void Crane::Dim::notifyForDriverChange(Relay* r, bool isOn)
{
    if( r->isOn() == isOn )
        return;

    if( mIsHoriz )
        mEther->sendInt(Cmd::CraneDriverH, mDir);
    else
        mEther->sendInt(Cmd::CraneDriverV, mDir);
}

void Crane::Dim::updateDriver()
{
    // PREVENT FROM RUNNING WITHOUT LASER !!!
    if( mDir && mLaser && !mLaser->isRuning() )
        return;

    // if not initialized - exit
    if( !mDriverDirMin || !mDriverDirPlus )
        return;

    /// here send start/stop commands to PWM trought relays
    switch(mDir)
    {
        case -1:
            notifyForDriverChange(mDriverDirPlus, false);
            mDriverDirPlus->off();

            notifyForDriverChange(mDriverDirMin, true);
            mDriverDirMin->on();
        break;
        case  0:
            notifyForDriverChange(mDriverDirMin, false);
            mDriverDirMin->off();

            notifyForDriverChange(mDriverDirPlus, false);
            mDriverDirPlus->off();
        break;
        case +1:
            notifyForDriverChange(mDriverDirMin, false);
            mDriverDirMin->off();

            notifyForDriverChange(mDriverDirPlus, true);
            mDriverDirPlus->on();
        break;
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
    mSwitchSetupIndex = 0;
    mPositionKnown = false;

    if( mSwitches )
    {
        for( int i = 0; i < mSwitchesCount; i ++)
        {
            if( !mSwitches[i] )
                continue;
            delete mSwitches[i];
            mSwitches[i] = nullptr;
        }

        delete mSwitches;
        mSwitches = nullptr;
        mSwitchesCount = 0;
    }

    if( !count  )
        return;

    mSwitchesCount = count;

    if( !mSwitches )
    {
        mSwitches = new TSwitch* [mSwitchesCount];
        for( int i = 0; i < mSwitchesCount; i ++)
            mSwitches[i] = nullptr;
    }
}

void Crane::Dim::setupSwitch(uint8_t inputPin, bool normalOn, float value)
{
    mSwitches[mSwitchSetupIndex++] = new TSwitch(inputPin, normalOn, value);
}

bool Crane::Dim::setupLaser(Device::Type type)
{
    if( mLaser )
        delete mLaser;

    mLaser = nullptr;
    mPositionKnown = false;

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

void Crane::Dim::setupEnd()
{
    // try to find position
    for( int i = 0; i < mSwitchesCount; i ++ )
    {
        if( mSwitches[i]->triggered() )
        {
            mPositionKnown = true;
            mP = mSwitches[i]->value();
            break;
        }
    }
}



bool Crane::Dim::moveDst(float p, bool isSimulation)
{
    // calculates direction depending of destination point
    mDir =  p > mP ? 1 : -1;

    // calculates destination distance
    if( isSimulation )
        mDP = p;
    else
        mDP = p + (mDir < 0 ? mDistStop : -mDistStop);

    // calculates distance to slowdown
    mDPSlow = p + (mDir < 0 ? mDistSlow : -mDistSlow);

    mIsDestination = true;

    // start laser
    if( mLaser && mDir )
        mLaser->start();

    // start fast
    slowdown(false);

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

bool Crane::Dim::moveDir(int dir, bool isFast)
{
    mDir = dir;
    mIsDestination = false;

    if( !mDir)
        stop();
    else
        slowdown(!isFast);

    // start laser
    if( mLaser && mDir )
        mLaser->start();

    return true;
}

void Crane::Dim::slowdown(bool is)
{    
    mDriverDirSlow->off(is);

    if( is )
        gLog.println("slowdown");// trash
  else
        gLog.println("fast");// trash

}

bool Crane::Dim::isSlowdown()
{
    if( !mDriverDirSlow )
        return false;

    return mDriverDirSlow->isOff();
}

bool Crane::Dim::stop()
{
    if( mLaser )
        mLaser->stopLater();

    mDir = 0;
    mSwitchIndex = -1;

    updateDriver();
    return true;
}

// returns false if update process should be interrupted
bool Crane::Dim::updateLaser()
{
    if( !mLaser )
        return true;

    // update laser
    mLaser->update();

    // initialize position if setup
    if( !mPositionKnown )
    {
        if( mLaser->isSetup() )
            measure();
    }

    if( mLaser->isRuning() )
    {
        mPositionKnown = true;
        mP = mLaser->distance();
    }

    return true;
}

// returns true if the crane has arrived
bool Crane::Dim::updateSwitches()
{
    if( (0 > mSwitchIndex) || !mSwitchesCount || !mSwitches || !swFirst() || !swLast() || !!sw(mSwitchIndex) )
        return false;


    // read all switches
    for( int i = 0; i < mSwitchesCount; i++)
        mSwitches[i]->update();

    // protect from exiting line
    // min max postition protection
    if( !mIsDestination && (swFirst()->triggered() || swLast()->triggered()) )
    {
        stop();
        return true;
    }

    // if its working on T-Switches and the switch if off
    // then it's arrived
    if( mSwitchIndex >= 0 && sw(mSwitchIndex)->triggered())
    {
        stop();
        return true;
    }

    return false;
}

bool Crane::Dim::updateDestination()
{
    // check for end position
    if( mDir > 0)
    {
        if( mP >= mDP )
        {
            stop();
            return true;
        }else
        if( mP >= mDPSlow && !isSlowdown() )
            slowdown();
    }
    else
    if( mDir < 0)
    {
        if( mP <= mDP )
        {
            stop();
            return true;
        }else
        if( mP <= mDPSlow && !isSlowdown() )
            slowdown();
    }

    return false;
}

bool Crane::Dim::update(bool isSimulation, float simSpeed)
{
    // do not update if paused
    if( mIsPaused )
        return false;

    // update position
    if( isSimulation )
    {
        simulate(simSpeed);
    }else
    {
        if( !updateLaser())
            return false;

        // update inverter
        updateDriver();

        if( updateSwitches() )
            return true;
    }


    if( mIsDestination )
        return updateDestination();

    return false;
}

void Crane::Dim::simulate(float speed)
{
    speed *= 0.01f;

    if( isSlowdown() )
        speed *= 0.5;

    if( !mDir )
        return;

    if( mDir > 0)
    {
        if( mPSim < mMax )
            mPSim += mV * speed;

        if( mPSim > mMax )
            mPSim = mMax;
    }else
    {
        if( mPSim > mMin )
            mPSim -= mV * speed;

        if( mPSim < mMin )
            mPSim = mMin;
    }

    if( mLaser )
        mP = mPSim;
    else
    if( mSwitches )
    {
        for( int i = 0; i < mSwitchesCount; i ++)
        {
            float dist = mSwitches[i]->value() - mPSim;
            if( dist < 0.0f ) dist = -dist;
            if( dist < 1 )
            {
                mP = mPSim;
                break;
            }
        }
    }

}

void Crane::Dim::setDistSlow(float d)
{
    if( d < mDistStop )
    {
        if( mIsHoriz)
            gLog.error(F("Horzontal dimension:"));
        else
            gLog.error(F("Vertical dimension:"));

        gLog.error(F("Slow distance cannot be less then stop distance!"));
        return;
    }

    mDistSlow = d;
}

void Crane::Dim::setDistStop(float d)
{
    if( d > mDistSlow )
    {
        if( mIsHoriz)
            gLog.error(F("Horzontal dimension:"));
        else
            gLog.error(F("Vertical dimension:"));
        gLog.error(F("Stop distance cannot be less then stop distance!"));
        return;
    }

    mDistStop = d;
}

float Crane::Dim::measure()
{
    if( mLaser && mLaser->measure())
    {
        mPositionKnown = true;
        mP = mLaser->distance();
        gLog.println( String(F("Laser dist:")) + String(laser()->distance()) + String(F(" mm")) );
        return mLaser->distance();
    }

    return 0.0f;
}

int16_t Crane::Dim::relay(int8_t r)
{
    switch(r)
    {
    case -1: return mDriverDirMin->pin();
    case  0: return mDriverDirSlow->pin();
    case  1: return mDriverDirPlus->pin();
    }

    return -1;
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

String Crane::Dim::printParams(int spaces)
{
    String sc = String(F(","));
    String sp = String(F(" "));
    String lp = String(F("("));
    String rp = String(F(")"));
    String dd = String(F(":"));
    String nl = String(F("\n"));
    String X = String(F("X"));
    String s;
    for( int i = 0; i < spaces; i ++)
        s += String(F(" "));

    String out = s + String(F("Zone (min, max): ")) + getMin() + sc + getMax() + nl;
    out += s + String(F("Invertor relays indices (min, plus, slow): ")) +
                        (mDriverDirMin ?  String(mDriverDirMin->index(), DEC) : X) + sc +
                        (mDriverDirPlus ? String(mDriverDirPlus->index(), DEC) : X) + sc +
                        (mDriverDirSlow ? String(mDriverDirSlow->index(), DEC) : X ) + nl;
    if( mLaser )
        out += s + String(F("Laser:")) + Device::name(mLaser->type());

    if( mSwitches )
    {
        out += s + String(F("Switches (pin, value) count=")) + mSwitchesCount + sp + dd + nl;
        String ss = s + s;
        for( int i = 0; i < mSwitchesCount; i ++)
        {
            if( mSwitches[i] )
                out += ss + mSwitches[i]->pin() + sc + mSwitches[i]->value() + nl;
            else
                out += ss + String(F("NULL")) + nl;
        }
    }

    out += s + String(F("Distance to slowdown:")) + mDistSlow;
    out += s + String(F("Distance to stop:")) + mDistStop;
    return out;
}

void Crane::Dim::pause(bool is)
{
    mIsPaused = is;
    mPositionKnown = false;

    if( is )
    {
        // stop all movement
        if( mDriverDirMin )
            mDriverDirMin->off();

        if( mDriverDirPlus )
            mDriverDirPlus->off();

        if( mLaser )
            mLaser->stopLater();
    }
}


//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////


Crane::Crane(EtherPort* ether, uint8_t index, float h, float v) :
    mIndex(index),
    mH(ether, index, true, h),
    mV(ether, index, false, v)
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

void Crane::pause(bool is)
{
    mH.pause(is);
    mV.pause(is);
}


void Crane::update(bool isSimulation, float simSpeed)
{
    if( mH.update(isSimulation, simSpeed) )
        mEther->sendCmd(Cmd::CraneArrivedH, mIndex);
    if( mV.update(isSimulation, simSpeed) )
        mEther->sendCmd(Cmd::CraneArrivedV, mIndex);
}

float Crane::measureH()
{
    return mH.measure();
}

void Crane::startSimulation()
{
    mH.startSimulation();
    mV.startSimulation();
}

