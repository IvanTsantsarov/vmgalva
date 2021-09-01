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
    start();
    return true;
}

bool LaserLase::update()
{
/* trash
    if( mIsStartCall ) {
        inject("No Echo!\nA:       10.923 m \n", true); // trash
    }
*/
    // trash comment
    if( !SerialPort::update())
        return false;
     // trash comment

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
    mIsRunning = mDistanceReal > 0;
    return Laser::update();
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


