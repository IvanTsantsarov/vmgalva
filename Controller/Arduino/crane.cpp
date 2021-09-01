#include "crane.h"
#include "logger.h"
#include "relay.h"
#include "controller.h"
#include "tswitch.h"
#include "sensorproximity.h"

#include "laserDimetix.h"
#include "laserLidar.h"
#include "laserLase.h"

#define LASER_STOP_AFTER_MSEK (2ul*60ul*60ul*1000ul)

//////////////////////////////////////////////////////////////////////////////////////////
/// Crane::Dim
//////////////////////////////////////////////////////////////////////////////////////////


void Crane::Dim::driverChange(Relay* r, bool isOn)
{
    if( r->isOn() == isOn )
        return;

    if( mIsHoriz )
        mCrane->eth()->sendInt(Cmd::CraneDriverH, mDir, mCrane->index());
    else
        mCrane->eth()->sendInt(Cmd::CraneDriverV, mDir, mCrane->index());

    r->on(isOn);
}

void Crane::Dim::updateDriver()
{
    if( mDirPrev == mDir ) {
        // nothing changed
        return;
    }

    // save prev direction
    mDirPrev = mDir;

    // TODO:
    // PREVENT FROM RUNNING WITHOUT LASER !!!
    if( mIsDestination && mLaser && !mLaser->isRuning() ) {
            return;
    }

    // if not initialized - exit
    if( !mDriverDirMin || !mDriverDirPlus )
        return;

    /// here send start/stop commands to PWM trought relays
    switch(mDir)
    {
        case -1:
            driverChange(mDriverDirPlus, false);
            driverChange(mDriverDirMin, true);
        break;
        case  0:
            driverChange(mDriverDirMin, false);
            driverChange(mDriverDirPlus, false);
        break;
        case +1:
            driverChange(mDriverDirMin, false);
            driverChange(mDriverDirPlus, true);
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

bool Crane::Dim::setupLaser(Device::Type type,
                            SerialType serialType,
                            SerialBaudrate serialBaudrate,
                            uint8_t serialIndex,
                            uint8_t rx, uint8_t tx)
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
    default:
        gLog.error(String(F("Laser unknown device type!")));
        return false;
    }

    switch(serialType) {
    case SerialType::Normal:
        mLaser->setupNormal(serialIndex, serialBaudrate);
        break;
    case SerialType::Software:
        mLaser->setupSoftware(rx, tx, serialBaudrate);
        break;
    case SerialType::RS485:
        mLaser->setupRS485(serialBaudrate);
        break;
    default:
        gLog.error(String(F("Laser unknown serial type:")) + mLaser->getName());
        return false;
    }

    return mLaser->setupLaser();
}

bool Crane::Dim::setupEnd()
{
    // check all switches
    for( int i = 0; i < mSwitchesCount; i ++ )
    {
        if( nullptr == mSwitches[i] )
        {
            gLog.error(String(F("Switch not setup!")) + String(i, DEC) );
            continue;
        }
        mSwitches[i]->read();
    }

    return true;
}

void Crane::Dim::set(float p, bool fromSwitch)
{
    mP = p;

    if( fromSwitch )
    {
        mIsCalm = true;
        mPPrev = mP;
        return;
    }

    // calculate delta of movement from previous position
    // and decide whether crane is calm or not
    float delta = mP - mPPrev;
    ABSF(delta);

    // TODO: this is not a fixed value
    bool is = mIsAdapt ? mAdaptError > delta : 0.1f < delta;

    // print out only when calm is changed
    if( is != mIsCalm)
        gLog.debug(dbgStr() + (is ? F("CALM") : F("NOT CALM")) );

    mIsCalm = is;
    mPPrev = mP;
}



bool Crane::Dim::moveDst(float p)
{
    // calculates direction depending of destination point
    mDir =  p > mP ? 1 : -1;

    // save real destination point
    mDPReal = p;

    // if crane is arrived, but currently adapting
    // than set destination point closer to the real position
    // (minus mAdaptDist), not like minus mDistStop
    if( mIsAdaptCurrent )
    {
        float offset = mP - p;
        ABSF(offset);
        if( offset > mDistStop )
            offset = mDistStop;
        else
            offset -= mAdaptStep;


        mDP = p + (0 > mDir? offset: -offset);
    }
    else
        mDP = p + (0 > mDir? mDistStop : -mDistStop);


    // calculates distance to slowdown
    mDPSlow = p + (0 > mDir ? mDistSlow : -mDistSlow);

    // rise destination flag
    mIsDestination = true;

    // start laser
    if( mLaser && mDir )
        mLaser->start();


    gLog.debug( dbgStr() + F("GOTO ") + SD(static_cast<int>(mDPReal)) + F(", STOP ON ") + SD(static_cast<int>(mDP)) );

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
        gLog.debug( dbgStr() + F("MOVE") );
    else
        gLog.debug( dbgStr() + F("STOP") );


    return true;
}

void Crane::Dim::slowdown(bool is)
{    
    if( mIsAdaptCurrent && !is )
    {
        // do not speed up if currently adapting
        return;
    }

    mDriverDirSlow->off(is);
    gLog.debug( dbgStr() +( is > 0 ? F("SLOW") : F("FAST")) );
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
    gLog.debug( dbgStr() + F("STOP") );

    updateDriver();
    return true;
}

bool Crane::Dim::stopNow()
{
    mDP = mDPReal = mP;
    mIsAdaptCurrent = false;
    return stop();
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
        // if setup is finished and laser is not running
        // measure one time to get the position
        if( mLaser->isSetup() && !mLaser->isRuning() )
            measure();
    }

    // if the laser is running, but position is not read
    // read the position from the laser and set flag
    // for known position in the laser, so the laser
    // will put this flag down when new measure arrived
    // This will guarantie, that we wll use only updated
    // measurement, but not the old data
    if( mLaser->isRuning() && !mLaser->isKnown() )
    {
        mPositionKnown = true;
        set( mLaser->distance(), false );
        mLaser->setKnown();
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
            set( s->value(), true );
        }
    }

    // Multiple triggers CANNOT be triggered at the same time!
    // print error message
    if( countTriggered > 1 )
    {
        mCrane->emergencyStop();
        mCrane->eth()->sendError(Err::SwitchMultiple, mCrane->index(), 0, Device::Type::TSwitch);
        String errStr(F("Multiple SW:"));

        for( uint16_t i = 0; i < mSwitchesCount; i++)
        {
            if( !sw(i)->triggered())
                continue;
            errStr += SD(i);
            if( --countTriggered )
                errStr += F(",");
        }
        gLog.error( errStr );

        return false;
    }


    return true;
}

bool Crane::Dim::updateAdapt()
{
    // check if deviation from real destination point is bigger
    // then deistance for adaptation
    // and move forward/backward to correct position
    float dev = mDPReal - mP;

    if( FABS(dev) > mAdaptDist )
    {
        mIsAdaptCurrent = true;
        gLog.debug( dbgStr() + F("ADAPT DIV=") + dev );
        moveDst(mDPReal);
        return false;
    }

    gLog.debug( dbgStr() + F("NO ADAPT DIV=") + dev );
    return true;
}


// build initial debug string
String Crane::Dim::dbgStr()
{
    return String(F("Crane ")) +
                SD(mCrane->index()) + SPACE +
                (mIsHoriz ? F(" H ") : F(" V ")) +
                mDir + SPACE +
                SD(static_cast<int>(mP)) + SPACE;
}

Crane::Dim::Dim(Crane *crane, bool isHoriz, float p)
    : mP(p), mCrane(crane), mIsHoriz(isHoriz)
{

}


bool Crane::Dim::updateDestination()
{
    // if there is no direction (crane must be stopped)
    if( !mDir) {
        // no need for adaptation if there is no destination
        if( !mIsDestination )
            return false;

        // adaptation is only posible, when the crane is calm!!
        if( mIsCalm ) {
            // if there is a deviation from target position
            // retur false
            if( !updateAdapt())
                return false;

            // Destination reached!
            // return true and set mIsDestination flag false
            mIsAdaptCurrent = false;
            mIsDestination = false;
            gLog.debug(dbgStr() + F("ARRIVED CALM"));
            return true;
        }

        return false;
    }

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

    // check for destination reached
    if( isStop )
    {
       stop();

       // if not adaptation - return true;
       // else the adaptation will be done in the begining of this function
       // and after crane is calm
       if( !mIsAdapt )
       {
           mIsDestination = false;
           gLog.debug( dbgStr() + F("ARRIVED NO ADAPT") );
           return true;
       }

       // still not sure if crane is stop moving
       return false;
    }

    // correct speed
    if( (isSlow || mIsAdaptCurrent) && !isSlowdown() )
        slowdown(true);
    else
    if( !isSlow && isSlowdown() )
        slowdown(false);

    return false;
}


// Returns true if the crane has arrived
// in current dimention (horizontal or vertical
bool Crane::Dim::update(bool isSimulation, float simSpeed, float frameSeconds)
{
    // do not update if paused
    if( mIsPaused || mIsWaiting )
        return false;


    // update position
    if( isSimulation )
    {
        int itt = static_cast<int>(simSpeed);
        for( int i = 0; i < itt; i ++ ) {
            simulate(mSpeed * frameSeconds);
        }
    }else
    {
        // if there is an error updating laser
        // do not proceed
        if( !updateLaser())
            return false;

        // update inverter if not simulation only!
        // this will switch on/off motors
        updateDriver();
    }



    // do not read switches when simulating
    // switches will be triggered from the simulation
    // with TSwitch::setTriggered()
    updateSwitches(!isSimulation);


    // if destination flag is up
    // and updateDestination returns true
    // it means that the crane has arrived
    if( mIsDestination )
        return updateDestination();

    return false;
}

void Crane::Dim::simulate(float simStep)
{
    float accel;
    if( mDir > 0)
    {
        accel = mSimA;
    }else
    if( mDir < 0)
    {
        accel = -mSimA;
    }else
    {
        accel = 0.0f;
    }

    if( isSlowdown() )
        accel *= 0.5f;

    mSimV += accel;
    mSimV /= mSimF;
    mSimP += mSimV;

    if( mSimP > mMax)
    {
        mSimP = mMax - 0.1f;
        mSimV = 0.0f;
    }
    else
    if(mSimP < mMin)
    {
        mSimP = mMin + 0.1f;
        mSimV = 0.0f;
    }

    if( mLaser ) {
        set( mSimP, false );
    } else
    if( mSwitches ) {
        // TODO: not accurate!! 100 is choosen because
        // sensor object is ~100 mm width
        float distMin = 100;
        for( uint16_t i = 0; i < mSwitchesCount; i ++)
        {
            TSwitch* s = sw(i);
            if( s )
                s->setTrigered(abs(s->value() - mSimP) < distMin);
        }
    }

}

void Crane::Dim::setDistSlow(float d)
{
    if( d < mDistStop )
    {
        gLog.error(dbgStr() + F("SLOW dist ") + d + " < STOP dist " + mDistStop );
        return;
    }

    mDistSlow = d;
}

void Crane::Dim::setDistStop(float d)
{
    if( d > mDistSlow )
    {
        gLog.error(dbgStr() + F("STOP dist ") + d + " > SLOW dist " + mDistSlow );
        return;
    }

    mDistStop = d;
}

void Crane::Dim::setAdaptive(bool is, uint16_t dist, uint8_t err, uint8_t step )
{
    mIsAdapt = is;
    mAdaptDist = static_cast<float>(dist);
    mAdaptError = static_cast<float>(err);
    mAdaptStep = static_cast<float>(step);
}

void Crane::Dim::setSimA(float simA)
{
    mSimA = simA;
    gLog.debug(dbgStr() + String(F(", SimA=")) + mSimA);
}

void Crane::Dim::setSimF(float simF)
{
    if( simF <= 1.0f )
        simF = 1.0f;

    mSimF = simF;
    gLog.debug(dbgStr() + String(F(", SimF=")) + mSimF);
}

float Crane::Dim::measure()
{
    if( mLaser && mLaser->measure())
    {
        mPositionKnown = true;
        set( mLaser->distance(), false );
        gLog.println( SF(Laser dist:) + String(laser()->distance()) + String(F(" mm")) );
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
        gLog.warning( F("Switches not created! ") );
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
    out += s + String(F("Speed: ")) + mSpeed + F(" mm/sec") + nl;
    out += s + String(F("Sim: Accel=")) + mSimA + F(", Frict=") + mSimF + nl;

    out += s + F("Adaptive stop: ");
    if( mIsAdapt )
        out += String(F("YES, dist=")) + static_cast<uint16_t>(mAdaptDist) +
                String(F(", err=")) + static_cast<uint8_t>(mAdaptError) +
                String(F(", step=")) + static_cast<uint8_t>(mAdaptStep) + nl;
    else
        out += SF(NO) + nl;


    if( mLaser ) {
        out += s + String(F("Laser:")) + Device::name(mLaser->type()) +
                (mLaser->isPrimary() ? F(" (primary,") : F(" (secondary,")) +
                (mLaser->isOposite() ? F("oposite)") : F("straight)")) + nl;
        out += s + String(F("  DistP:")) + int(mLaser->distP()) + sc +
                   String(F(" DistS:")) + int(mLaser->distS()) + sc +
                   String(F(" Corr:")) + int(mLaser->correction()) + nl;

        out += s + String(F("  ") + mLaser->portSettingsString()) + nl;
    }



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
    mSimP = mP;

    for( int i = 0; i < mSwitchesCount; i ++)
    {
        if( sw(i) )
            sw(i)->setTrigered(false);
    }
}


void Crane::Dim::stopDriver()
{
    // stop all movement
    if( mDriverDirMin )
        mDriverDirMin->off();

    if( mDriverDirPlus )
        mDriverDirPlus->off();

    if( mLaser )
        mLaser->stopLater(LASER_STOP_AFTER_MSEK);

    mPositionKnown = false;
}

void Crane::Dim::pause(bool is)
{
    mIsPaused = is;

    if( is ) {
        stopDriver();
    }
}

void Crane::Dim::wait(bool is)
{
    mIsWaiting = is;

    if( is ) {
        stopDriver();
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

    //trash begin
/*
    if( mIndex > 0) {
        mH.set(24000, false);
    }
*/
    // trash end


}

bool Crane::setupEnd()
{
    mH.wait(false);
    mV.wait(false);
    if( mH.setupEnd() && mV.setupEnd() ) {
            return true;
    }

    mPlc->eth()->sendError(Err::SetupError, index());
    return false;
}


void Crane::stop()
{
    mH.stop();
    mV.stop();
}

void Crane::stopNow()
{
    mH.stopNow();
    mV.stopNow();
}

void Crane::pause(bool is)
{
    mH.pause(is);
    mV.pause(is);
}


void Crane::update(bool isSimulation, float simSpeed, float frameSeconds)
{
    if( mH.update(isSimulation, simSpeed, frameSeconds) ) {
        mPlc->eth()->sendCmd(Cmd::CraneArrivedH, mIndex);
    }

    if( mV.update(isSimulation, simSpeed, frameSeconds) ) {
        mPlc->eth()->sendCmd(Cmd::CraneArrivedV, mIndex);
    }
}

float Crane::measureH()
{
    return mH.measure();
}

void Crane::startSimulation()
{
    stop();
    mH.startSimulation();
    mV.startSimulation();
}

void Crane::emergencyStop()
{
    if( !mPlc->isPaused())
    {
        gLog.error( String(F("Crane ")) + SD(index()) + SPACE + F(" EMERGENCY STOP!"));
        mPlc->pause(true);
    }
}

EtherPort *Crane::eth()
{
    if( mPlc )
        return mPlc->eth();
    return nullptr;
}


// Desides where to stop, or to push other crane
bool Crane::checkCollision(Crane *other, float minDistance)
{
    EtherPort* e = eth();

    if( !e) {
        return false;
    }

    bool isLeft = index() < other->index();

    float dist = isLeft ?
                other->left() - right() :
                left() - other->right();

    // travel in the direction of collition
    bool isInCollisionDir = isLeft ? H().dir() > 0 : H().dir() < 0;

    // there is a danger of collision
    bool isCollisionDanger = (dist < minDistance) && isInCollisionDir;

    float minDistOK = minDistance + mWidth * 0.25f;

    // no danger of collition if not too close or it travels in the other direction
    bool isCollisionSave = (dist > minDistOK) || (H().dir() && !isInCollisionDir);

    // test if it's not wating
    if( !isWaiting() ) {
        if( isCollisionDanger ) {
            wait(true);
            e->sendBool(isLeft ? Cmd::CraneRightCollision : Cmd::CraneLeftCollision, true, index());
        }
    }else{
        // if it's waiting
        if( isCollisionSave ) {
            // and there is no danger of collision - just free it from waiting
            wait(false);
            e->sendBool(isLeft ? Cmd::CraneRightCollision : Cmd::CraneLeftCollision, false, index());
        }
    }

    return true;
}

/*
// Desides where to stop, or to push other crane
bool Crane::checkCollision(Crane *rightCrane, float minDistance)
{
    EtherPort* e = eth();

    if( !e) {
        return false;
    }

    float dist = rightCrane->left() - right();
    // travel in the direction of collition
    bool isInCollisionDir = H().dir() > 0;

    // there is a danger of collision
    bool isCollisionDanger = (dist < minDistance) && isInCollisionDir;

    float minDistOK = minDistance + mWidth * 0.25f;

    // no danger of collition if not too close or it travels in the other direction
    bool isCollisionSave = (dist > minDistOK) || (H().dir() && !isInCollisionDir);

    // test if it's not wating
    if( !isWaiting() ) {
        if( isCollisionDanger ) {
            wait(true);
            rightCrane->wait(true);
            e->sendBool(Cmd::CraneRightCollision, true, index());
            e->sendBool(Cmd::CraneLeftCollision, true, rightCrane->index());
        }
    }else{
        // if it's waiting
        if( isCollisionSave ) {
            // and there is no danger of collision - just free it from waiting
            wait(false);
            rightCrane->wait(false);
            e->sendBool(Cmd::CraneRightCollision, false, index() );
            e->sendBool(Cmd::CraneLeftCollision, false, rightCrane->index() );
        }
    }

    return true;
}

*/
