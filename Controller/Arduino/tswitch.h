#ifndef TSWITCH_H
#define TSWITCH_H

#include "includes.h"

class TSwitch
{
    uint8_t mPin = 0x55;
    uint16_t mIndex = 0xFFFF;
    bool mIsNormalOn = false;
    bool mIsOn = false;
    float mValue;
public:
    TSwitch(uint8_t inputNum, uint16_t index, bool normalOn, float value = 0.0f);
    uint8_t pin(){ return mPin; }
    uint16_t index(){ return mIndex; }
    float value(){ return mValue; }
    bool read(); // returns true if inverted
    bool isOn(){ return mIsOn; }
    bool isOff(){ return !mIsOn; }
    bool isNormalOn(){ return mIsNormalOn; }
    bool triggered();
    void setTrigered(bool is = true);
};



#endif // TSWITCH_H


