#ifndef TSWITCH_H
#define TSWITCH_H

#include "includes.h"

class TSwitch
{
    uint8_t mPin = 255;
    bool mIsOn = false;
    bool mIsNormalOn = false;
    float mValue;
public:
    TSwitch(uint8_t inputNum, bool normalOn, float value = 0.0f);
    uint8_t pin(){ return mPin; }
    float value(){ return mValue; }
    bool read(); // returns true if inverted
    bool isOn(){ return mIsOn; }
    bool isOff(){ return !mIsOn; }
    bool isNormalOn(){ return mIsNormalOn; }
    bool triggered() { return mIsNormalOn ? (isOn() ? false : true) : (isOn() ? true : false); }
    void setTrigered(bool is = true);
};

#endif // TSWITCH_H
