#include "laserLase.h"

/*
ELD  P User manual
Page 42 of 81 © LASE Industrielle Lasertechnik GmbH
Baudrate: between 1200 and 19200
(it is recommended that you work with
19200 baud. This speeds up
communication with the ELD P)
Data bits: 8
Parity: none
Stop bits: 1
Protocol: none
*/

LaserLase::LaserLase(uint8_t deviceID) :
    Laser(Device::Type::LaseELD_P, deviceID, (uint8_t*)LaserLase_FOOTER, LaserLase_FOOTER_LEN, LaserLase_BYTES_NUM)
{

}

bool LaserLase::setupLaser()
{
    mIsMeasurementOk = false;
    pointerOn(true);
    return true;
}

bool LaserLase::update()
{
    if( !SerialPort::update())
        return false;

    // here for stopLater() update
    Laser::update();

    char digit[10] = {0};
    int len = bufferLen();
    int index = 0;
    for( int i = 0; i < len; i ++ )
    {
        char ch = toByte(i);
        if( ch >= '0' && ch <= '9')
            digit[index++] = ch;
        if( 'm' == ch) {
            break;
        }
    }

    mDistanceReal = atoi(digit);

    // Serial.println(digit); // trash
    // Serial.println(mDistanceReal); // trash

    mIsKnown = false; // new data has arrived
    mIsRunning = mDistanceReal > 0;

    calcPosition();
    return true;
}

bool LaserLase::measure()
{
    return mIsMeasurementOk;
}


void LaserLase::start()
{
    print("M");
    mIsStartCall = true;
}

void LaserLase::stop()
{
    print("S");
    mIsStartCall = false;
}

void LaserLase::pointerOn(bool is)
{
    if( is ) {
        stop();
    }

    print(is ? "P" : "O");
}

void LaserLase::simulate()
{
    // mSimulatationPos
}

bool LaserLase::test()
{
    pointerOn(true);
    return true;
}


