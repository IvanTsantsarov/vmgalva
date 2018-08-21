#include "includes.h"
#include "laser.h"

Laser::Laser(Device::Type type, uint8_t deviceID, uint8_t index, int bufferSize, uint8_t *header, int headerLen) :
    Device(type),
    SerialPort( index, bufferSize, header, headerLen ),
    mDeviceID(deviceID)
{

}

Laser::Laser(Device::Type type, uint8_t deviceID, uint8_t index, uint8_t* footer, uint8_t footerLen, int bufferSize) :
    Device(type),
    SerialPort (index, footer, footerLen, bufferSize ),
    mDeviceID(deviceID)
{

}

Laser::~Laser()
{
    stop();
}




