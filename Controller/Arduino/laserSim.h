#ifndef LASERSIM_H
#define LASERSIM_H

#include "laser.h"

#define LaserSim_SERIAL_ID 1
#define LaserSim_BYTES_NUM 100
#define LaserSim_FOOTER_LEN 2
#define LaserSim_FOOTER "\r\n" // <trm>
#define LaserSim_BAUDRATE 19200
#define LaserSim_MAX_NUMBER_LEN 8


class LaserSim : public Laser
{
public:
    LaserSim(uint8_t deviceID);

    bool setup(){ return true; }
    bool update(){ return true; }
    bool measure(){ return false; }
    void start(){ }
    void stop(){ }
};

#endif // LASERSIM_H


