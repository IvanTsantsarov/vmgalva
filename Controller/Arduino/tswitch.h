#ifndef TSWITCH_H
#define TSWITCH_H

#include "includes.h"

class TSwitch
{
    uint8_t mPin = 255;
    bool mIsOn = false;
public:
    TSwitch(uint8_t inputNum);
    bool update(); // returns true if inverted
    bool isOn(){ return mIsOn; }
    bool isOff(){ return !mIsOn; }
};

#endif // TSWITCH_H
