#ifndef ANALOG420_H
#define ANALOG420_H

#include "includes.h"
#include "device.h"

class Analog420 : public Device
{
    uint8_t mPin;
    int mMin;
    int mMax;
    int mDelta;
public:
    Analog420(uint8_t pin, int minValue = 0, int maxValue = 0xFFFF);
    int read420();
    int read420Scaled();
};

#endif // ANALOG420_H


