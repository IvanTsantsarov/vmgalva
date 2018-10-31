#include "analog420.h"


Analog420::Analog420(uint8_t pin, int minValue, int maxValue) :
    Device(Device::Type::Proximity),
    mPin(pin), mMin(minValue), mMax( maxValue)
{
    mDelta = mMax - mMin;
}

int Analog420::read420()
{
    return analogRead(mPin);
}

int Analog420::read420Scaled()
{
    int val = read420();
    return mMin + mDelta * val / 0xFFFF;
}


