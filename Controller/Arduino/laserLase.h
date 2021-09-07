#ifndef LASERLASE_H
#define LASERLASE_H

#include "laser.h"

#define LaserLase_SERIAL_ID 2
#define LaserLase_BYTES_NUM 100
#define LaserLase_FOOTER_LEN 1
#define LaserLase_FOOTER "m" // should be configured with terminal to output in milimeters
#define LaserLase_BAUDRATE 19200
#define LaserLase_MAX_NUMBER_LEN 16


class LaserLase : public Laser
{
    bool mIsStartCall = false;
    bool mIsMeasurementOk = false;

public:
    LaserLase(uint8_t deviceID = -1);

    bool setupLaser();
    bool update();
    bool measure(); // measure one time
    void start(); // start meaasuring
    void stop(); // stop measuring
    void pointerOn(bool is);
    void simulate();
    bool test();

};

#endif // LASERLASE_H


