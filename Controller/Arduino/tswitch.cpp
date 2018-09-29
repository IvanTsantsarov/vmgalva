#include "tswitch.h"

TSwitch::TSwitch(uint8_t inputNum, bool normalOn, float value)
    : mPin(inputNum + CONTROLLINO_A0), mIsNormalOn(normalOn), mValue(value)
{

    pinMode(mPin, INPUT);
    delay(10);
    mIsOn = digitalRead(mPin);
}

bool TSwitch::update()
{
    bool isOn = digitalRead(mPin);
    bool result = isOn != mIsOn;
    mIsOn = isOn;
    return result;
}
