#include "includes.h"
#include "laser.h"

Laser::Laser(Device::Type type, int deviceID, uint8_t index, int bufferSize, uint8_t *header, int headerLen) :
    Device(type, deviceID),
    SerialPort( index, bufferSize, header, headerLen )
{

}

Laser::Laser(Device::Type type, int deviceID, uint8_t index, uint8_t* footer, uint8_t footerLen, int bufferSize) :
    Device(type, deviceID),
    SerialPort (index, footer, footerLen, bufferSize )
{

}

Laser::~Laser()
{
    stop();
}




