#ifndef LASERLASE_H
#define LASERLASE_H

#include "laser.h"

#define LaserLase_SERIAL_ID 2
#define LaserLase_BYTES_NUM 100
#define LaserLase_FOOTER_LEN 2
#define LaserLase_FOOTER "mm" // should be configured with terminal to output in milimeters
#define LaserLase_BAUDRATE 19200
#define LaserLase_MAX_NUMBER_LEN 16


class LaserLase : public Laser
{
public:
    LaserLase(uint8_t deviceID = -1);

    bool setup(bool isSoftwareSerial, uint8_t rx, uint8_t tx);
    bool update();
    bool measure(){ return false; } // measure one time
    void start(); // start meaasuring
    void stop(); // stop measuring
    void pointerOn(bool is);
    void simulate();

};

#endif // LASERLASE_H


