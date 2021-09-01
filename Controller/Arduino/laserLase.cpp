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
    Laser(Device::Type::LaseELD_P, deviceID, LaserLase_SERIAL_ID, (uint8_t*)LaserLase_FOOTER, LaserLase_FOOTER_LEN, LaserLase_BYTES_NUM)
{

}

bool LaserLase::setup(bool isSoftwareSerial, uint8_t rx, uint8_t tx)
{
#ifdef __PC__
    SerialParams* p = new SerialParams;
    p->mDataBits = SerialParams::DataBits::Data7;
    p->mParity = SerialParams::Parity::Even;
    p->mStopBits = SerialParams::StopBits::One;
    p->mFC = SerialParams::FlowControl::SW;

#ifdef __linux__
    p->mName = "ttyUSB0";
#else
    p->mName = "COM7";
#endif
#else
    unsigned int p = SERIAL_7E1;
#endif

    // Laser::setup(isSoftwareSerial, rx, tx);
    SerialPort::begin( LaserLase_BAUDRATE, p );
    print("P");
    return true;
}

bool LaserLase::update()
{
    if( !SerialPort::update())
        return false;

    char digit[10] = {0};
    int len = bufferLen();
    int index = 0;
    for( int i = 0; i < len; i ++ )
    {
        char ch = toByte(i);
        if( ch >= '0' && ch <= '9')
            digit[index++] = ch;
    }

    mDistanceReal = atoi(digit);
    return true;
}


void LaserLase::start()
{
    print("M");
}

void LaserLase::stop()
{
    print("S");
}

void LaserLase::pointerOn(bool is)
{
    print(is ? "P" : "O");
}

void LaserLase::simulate()
{

}


