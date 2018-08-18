#include "includes.h"
#include "laser.h"

Laser::Laser(uint8_t deviceID, uint8_t index, int bufferSize, uint8_t *header, int headerLen) :
    SerialPort( index, bufferSize, header, headerLen ),
    mDeviceID(deviceID)
{

}

Laser::Laser(uint8_t deviceID, uint8_t index, uint8_t* footer, uint8_t footerLen, int bufferSize) :
    SerialPort (index, footer, footerLen, bufferSize ),
    mDeviceID(deviceID)
{

}


Laser::~Laser()
{
    stop();
}




