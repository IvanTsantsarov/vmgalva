#include "includes.h"
#include "laser.h"
#include "logger.h"

#define LASER_NEVER_STOP 1

Laser::Laser(Device::Type type, int deviceID, int bufferSize, uint8_t *header, int headerLen) :
    Device(type, deviceID),
    SerialPort(bufferSize, header, headerLen)
{

}

Laser::Laser(Device::Type type, int deviceID, uint8_t* footer, uint8_t footerLen, int bufferSize) :
    Device(type, deviceID),
    SerialPort(footer, footerLen, bufferSize )
{

}

Laser::~Laser()
{

}


bool Laser::update()
{
    if( mIsShowInLogger) {
        gLog.println(toString());
    }

    if( mIsSimulation) {
        simulate();
        return true;
    }

    if( mIsRunning )
    {
        // recalculate distance to put in the same coordinate system
        if( !mIsPrimary ) {
            if( mIsOposite ) {
                mDistanceCalc = mDistP + mDistS - mDistanceReal + mCorrection;
            } else {
                mDistanceCalc = mDistP - mDistS + mDistanceReal + mCorrection;
            }
        }else {
            mDistanceCalc = mDistanceReal + mCorrection;
        }

        if( mDistanceCalc < 0 ) {
            mDistanceCalc = 0;
        }

        if( mIsStopping && millis() > mCmdTimeout )
        {
            stop();
            mCmdTimeout = millis() + LASER_CMD_TIMEOUT;
            gLog.debug(F("Laser stop timeout"));
        }

        mIsStarting = false;
    }else
    {
        if( mIsStarting && millis() > mCmdTimeout )
        {
            start();
            mCmdTimeout = millis() + LASER_CMD_TIMEOUT;
            gLog.debug(F("Laser start timeout"));
        }

        mIsStopping = false;
    }

    if( !mStopingLaterTimeout)
        return false;

    if( millis() > mStopingLaterTimeout )
    {
        stop();
        mStopingLaterTimeout = 0;
        return true;
    }

    return false;
}

void Laser::calcPosition()
{
    if( !isRuning()) {
        return;
    }

    // recalculate distance to put in the same coordinate system
    if( !mIsPrimary ) {
        if( mIsOposite ) {
            mDistanceCalc = mDistP + mDistS - mDistanceReal + mCorrection;
        } else {
            mDistanceCalc = mDistP - mDistS + mDistanceReal + mCorrection;
        }
    }else {
        mDistanceCalc = mDistanceReal + mCorrection;
    }

    if( mDistanceCalc < 0 ) {
        mDistanceCalc = 0;
    }
}

void Laser::start()
{
    if( mIsStarting )
        return;

    mStopingLaterTimeout = 0;
    mIsStopping = false;
    mIsStarting = true;
    mCmdTimeout = millis() + LASER_CMD_TIMEOUT;

    gLog.debug(F("Laser start"));
}

void Laser::stop()
{
    if( mIsStopping )
        return;

    mStopingLaterTimeout = 0;
    mIsStopping = true;
    mIsStarting = false;

    mCmdTimeout = millis() + LASER_CMD_TIMEOUT;
    gLog.debug( SF(Laser stop));
}

void Laser::stopLater(unsigned long msec)
{
    if( mStopingLaterTimeout )
        return;

    mStopingLaterTimeout = millis() + msec;
    gLog.debug( String(F("Laser stopLater ")) + msec);

}






