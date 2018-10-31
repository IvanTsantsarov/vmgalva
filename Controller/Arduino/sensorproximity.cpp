#include "sensorproximity.h"

SensorProximity::SensorProximity(uint8_t pin) :
    Analog420(pin)
{

}

bool SensorProximity::objectPresent()
{
    return read420() > 10;
}


