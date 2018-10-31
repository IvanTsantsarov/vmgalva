#ifndef RELAY_H
#define RELAY_H

#include "includes.h"

#define RELAYS_COUNT 9

class Relay
{
    int16_t mIndex = -1;
    bool mIsOn = false;
public:
    Relay(int16_t index);
    void on(bool is = true);
    void off(bool is = true);
    bool isOn(){ return mIsOn; }
    bool isOff(){ return !mIsOn; }
    inline int16_t pin(){ return mIndex + CONTROLLINO_R0; }
    inline int16_t index(){ return mIndex; }
    static void allOff();
};

#endif // RELAY_H


