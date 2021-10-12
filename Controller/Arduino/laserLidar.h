#ifndef LaserLidar_H
#define LaserLidar_H

#include "laser.h"

#define LaserLidar_SERIAL_ID 2
#define LaserLidar_BYTES_NUM 9
#define LaserLidar_HEADER_LEN 2

class LaserLidar : public Laser
{
    static uint8_t mHeader[LaserLidar_HEADER_LEN];
private:
	uint16_t mStrength = 0;	// signal strength
	uint8_t mReliab = 0;	// data relaibility
    //uint8_t mExposure = 0; // expotior time

public:
    LaserLidar();

    bool setupLaser(){return true;}
    bool update();
    virtual bool measure(){ return false; } // measure one time
    virtual void start(){} // start meaasuring
    virtual void stop(){} // stop measuring
    void pointerOn(bool is){}

	uint16_t strength(){ return mStrength; }
	bool isRelaible(){ return mReliab >= 7; }

    void simulate();

};

#endif // LaserLidar_H


