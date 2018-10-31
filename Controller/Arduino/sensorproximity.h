#ifndef SENSORPROXIMITY_H
#define SENSORPROXIMITY_H

#include "analog420.h"

class SensorProximity : public Analog420
{
public:
    SensorProximity(uint8_t pin);
    bool objectPresent();
};

#endif // SENSORPROXIMITY_H


