#include "crane.h"
#include "logger.h"
#include "relay.h"
#include "controller.h"
#include "tswitch.h"
#include "sensorproximity.h"

#include "laserDimetix.h"
#include "laserLidar.h"
#include "laserLase.h"
#include "laserSim.h"

#define LASER_STOP_AFTER_MSEK (2*60*60*1000)

//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////


void Crane::Dim::notifyForDriverChange(Relay* r, bool isOn)
{
    if( r->isOn() == isOn )
        return;

    if( mIsHoriz )
        mCrane->eth()->sendInt(Cmd::CraneDriverH, mDir);
    else
        mCrane->eth()->sendInt(Cmd::CraneDriverV, mDir);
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
    mSwitches[mSwitchSetupIndex] = new TSwitch(inputPin, mSwitchSetupIndex, normalOn, value);
    mSwitchSetupIndex++;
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
        mCrane->eth()->sendError(Err::LaserNoSignal, mLaser->id(), 0, mLaser->type() );

    return true;
}

bool Crane::Dim::setupEnd()
{
    // check all switches
    for( int i = 0; i < mSwitchesCount; i ++ )
    {
        if( nullptr == mSwitches[i] )
        {
            gLog.error(String(F("Switch not setup!")) + String(i, DEC) );
            return false;
        }
        mSwitches[i]->setTrigered(false);
    }

    return true;
}



bool Crane::Dim::moveDst(float p, bool isSimulation)
{
    // calculates direction depending of destination point
    mDir =  p > mP ? 1 : -1;

    // save real destination point
    mDPReal = p;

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


    gLog.debug( String(F("Crane GOTO ")) +
                SD(mCrane->index()) +
                (mIsHoriz ? F(" H ") : F(" V ")) +
                SD(static_cast<int>(p)) );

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

    if( dir )
        gLog.debug( String(F("Crane MOVE ") )+
                    SD(mCrane->index()) +
                    (mIsHoriz ? F(" H ") : F(" V ")) +
                    ( dir > 0 ? F(" +") : F(" -")) );

    return true;
}

void Crane::Dim::slowdown(bool is)
{    
    mDriverDirSlow->off(is);

    gLog.debug( String(F("Crane ") )+
                SD(mCrane->index()) +
                (mIsHoriz ? F(" H ") : F(" V ")) +
                ( is > 0 ? F(" SLOW") : F(" FAST")) );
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
        mLaser->stopLater(LASER_STOP_AFTER_MSEK);

    mDir = 0;

    gLog.debug( String(F("Crane STOP ")) + SD(mCrane->index()) );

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
bool Crane::Dim::updateSwitches( bool isRead )
{
    if( !mSwitchesCount || !mSwitches )
        return true;

    if( !swFirst() || !swLast() )
        return false;

    // read all switches
    int countTriggered = 0;
    for( int i = 0; i < mSwitchesCount; i++)
    {
        TSwitch* s = mSwitches[i];

        // send notification to control panel if switch's state is changed
        if( isRead && s->read() )
        {
            Cmd cmd = mIsHoriz ?
                      (s->isOn() ? Cmd::SwitchHOn : Cmd::SwitchHOff) :
                      (s->isOn() ? Cmd::SwitchVOn : Cmd::SwitchVOff);
            mCrane->eth()->sendInt( cmd, s->index(), mCrane->index());
        }
        
        // if on switch is triggered - set it's value to position
        if( s->triggered())
        {
            countTriggered ++;
            mP = s->value();
            // gLog.print(SF(Pos=) + SPACE + SD(static_cast<int>(mP))); // trash
        }
    }

    if( countTriggered > 1 )
    {
        mCrane->emergencyStop();
        mCrane->eth()->sendError(Err::SwitchMultiple, mCrane->index(), 0, Device::Type::TSwitch);
        gLog.error(F("Multiple switches trigered:"));

        for( uint16_t i = 0; i < mSwitchesCount; i++)
        {
            if( !sw(i)->triggered())
                continue;
            gLog.print(SD(i));
            if( --countTriggered )
                gLog.print(F(","));
        }
        gLog.println(" ");

        return false;
    }


    return true;
}

bool Crane::Dim::updateDestination(bool isSimulation)
{
    if( !mDir)
        return false;

    bool isStop = false;
    bool isSlow = false;

    // check for end position
    if( mDir > 0)
    {
        if( mP >= mDP ) isStop = true;
        else
        if( mP >= mDPSlow  ) isSlow = true;
    }
    else
    if( mDir < 0)
    {
        if( mP <= mDP ) isStop = true;
        else
        if( mP <= mDPSlow ) isSlow = true;
    }

    // correct speed
    if( isSlow && !isSlowdown() )
        slowdown(true);
    else
    if( !isSlow && isSlowdown() )
        slowdown(false);

    // check for destination reached
    if( isStop )
    {
        // if adaptive stop is enabled
        if( mIsAdapt )
        {
            // check if deviatio from real destination point is bigger
            // then deistance for adaptation
            // and move forward/backward to correct position
            float dev = mDPReal - mDP;

            // get absolute value of deviation
            if( dev < 0.0f ) dev = -dev;

            if( dev > mDistAdapt )
            {
                gLog.debug( (mIsHoriz ? SF(H) : SF(V)) + F(" adapt = ") + dev );
                moveDst(mDPReal, isSimulation);
                return false;
            }
        }

        stop();
        return true;
    }

    return false;
}

bool Crane::Dim::update(bool isSimulation, float simStep)
{
    // do not update if paused
    if( mIsPaused )
        return false;

    // update position
    if( isSimulation )
    {
        simulate(simStep);
    }else
    {
        if( !updateLaser())
            return false;

        // update inverter
        updateDriver();
    }

    // do not read switches when simulating
    // switches will be triggered from the simulation
    // with TSwitch::setTriggered()
    updateSwitches(!isSimulation);


    if( mIsDestination )
        return updateDestination(isSimulation);

    return false;
}

void Crane::Dim::simulate(float simStep)
{
    if( isSlowdown() )
        simStep *= 0.5;

    if( !mDir )
        return;

    if( mDir > 0)
    {
        if( mPSim < mMax )
            mPSim += simStep;

        if( mPSim > mMax )
            mPSim = mMax;

        // gLog.print(SD(static_cast<int>(mPSim)) + F(",")); // trash
    }else
    {
        if( mPSim > mMin )
            mPSim -= simStep;

        if( mPSim < mMin )
            mPSim = mMin;

        // gLog.print(SD(static_cast<int>(mPSim)) + F(",")); // trash
    }

    if( mLaser )
        mP = mPSim;
    else
    if( mSwitches )
    {
        for( uint16_t i = 0; i < mSwitchesCount; i ++)
        {
            TSwitch* s = sw(i);
            if( !s )
                continue;

            if( s->triggered() )
                s->setTrigered(false);
        }

        float distMin = simStep;
        for( uint16_t i = 0; i < mSwitchesCount; i ++)
        {
            TSwitch* s = sw(i);
            if( nullptr == s )
                continue;

            float dist = s->value() - mPSim;
            if( dist < 0.0f ) dist = -dist;
            if( dist < distMin )
            {
                s->setTrigered();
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

void Crane::Dim::setAdaptive(bool is, uint16_t dist)
{
    mIsAdapt = is;
    mDistAdapt = static_cast<float>(dist);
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
        mCrane->eth()->sendError(Err::SwitchNull, mCrane->index(), index, Device::Type::TSwitch);
        return nullptr;
    }

    if( index >= mSwitchesCount )
    {
        gLog.warning( String(F("Requested index of switch outside of the bounds! ")) + String(index, DEC) );
        mCrane->eth()->sendError(Err::SwitchNull, mCrane->index(), index, Device::Type::TSwitch);
        return nullptr;
    }

    if( nullptr == mSwitches[index])
    {
        gLog.warning( String(F("Requested index of switch not created!! ")) + String(index, DEC) );
        mCrane->eth()->sendError(Err::SwitchNull, mCrane->index(), index, Device::Type::TSwitch);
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

    out += s + String(F("Distance to slowdown:")) + mDistSlow;
    out += s + String(F("Distance to stop:")) + mDistStop + nl;

    if( mLaser )
        out += s + String(F("Laser:")) + Device::name(mLaser->type()) + nl;

    out += s + F("Adaptive stop: ");
    if( mIsAdapt )
        out += String(F("YES, dist =")) + static_cast<uint16_t>(mDistAdapt) + nl;
    else
        out += SF(NO) + nl;

    if( mSwitches )
    {
        out += s + String(F("Switches (pin, value) count=")) + mSwitchesCount + sp + dd + nl;
        String ss = s + s;
        for( int i = 0; i < mSwitchesCount; i ++)
        {
            if( mSwitches[i] )
                out += ss + mSwitches[i]->pin() + sc + mSwitches[i]->value() + sp
                        + (mSwitches[i]->isNormalOn() ? F("normal ON") : F("normal OFF")) + nl;
            else
                out += ss + String(F("NULL")) + nl;
        }
    }

    return out;
}

void Crane::Dim::startSimulation()
{
    mPSim = mP;

    for( int i = 0; i < mSwitchesCount; i ++)
    {
        if( sw(i) )
            sw(i)->setTrigered(false);
    }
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
            mLaser->stopLater(LASER_STOP_AFTER_MSEK);
    }
}


//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////


Crane::Crane(Controller *plc, uint8_t index, float h, float v) :
    mPlc(plc),
    mIndex(index),
    mH(this, true, h),
    mV(this, false, v)
{

}

bool Crane::setupEnd()
{
    if( mH.setupEnd() && mV.setupEnd() )
            return true;
    mPlc->eth()->sendError(Err::SetupError, index());
    return false;
}


void Crane::stop()
{
    if( mH.stop() && !mH.isManual() )
    {
        mPlc->eth()->sendCmd(Cmd::CraneArrivedH, mIndex);
    }

    if( mV.stop() && !mV.isManual() )
    {
          mPlc->eth()->sendCmd(Cmd::CraneArrivedV, mIndex);
    }
}

void Crane::pause(bool is)
{
    mH.pause(is);
    mV.pause(is);
}


void Crane::update(bool isSimulation, float simStep)
{
    if( mH.update(isSimulation, simStep) )
        mPlc->eth()->sendCmd(Cmd::CraneArrivedH, mIndex);
    if( mV.update(isSimulation, simStep) )
        mPlc->eth()->sendCmd(Cmd::CraneArrivedV, mIndex);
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

void Crane::emergencyStop()
{
    if( !mPlc->isPaused())
    {
        gLog.error(SF("Crane ") + SD(index()) + F(" emergency stop!"));
        mPlc->pause(true);
    }
}

EtherPort *Crane::eth()
{
    if( mPlc )
        return mPlc->eth();
    return nullptr;
}


