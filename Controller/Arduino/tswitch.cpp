#include "tswitch.h"

TSwitch::TSwitch(uint8_t inputNum, bool normalOn, float value)
    : mPin(inputNum + CONTROLLINO_A0), mIsNormalOn(normalOn), mValue(value)
{

    pinMode(mPin, INPUT);
    delay(10);
    mIsOn = digitalRead(mPin);
}

bool TSwitch::read()
{
    // not readable
    if( 255 == mPin)
        return true;

    bool isOn = digitalRead(mPin);
    bool result = isOn != mIsOn;
    mIsOn = isOn;
    return result;
}

void TSwitch::setTrigered(bool is)
{
    mIsOn = mIsNormalOn ? false : true;
    if( !is)
        mIsOn = !mIsOn;

#ifdef __PC__
    gSim->setPinValue(mPin, mIsOn ? HIGH : LOW);
#endif
}

bool TSwitch::triggered()
{
    return mIsNormalOn ?
                (isOn() ? false : true) :
                (isOn() ? true : false);
}

