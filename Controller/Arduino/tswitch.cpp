#include "tswitch.h"
#include "logger.h"

TSwitch::TSwitch(uint8_t inputNum, uint16_t indexVal, bool normalOn, float value)
    : mPin(inputNum + CONTROLLINO_A0), mIndex(indexVal), mIsNormalOn(normalOn), mValue(value)
{

    pinMode(mPin, INPUT);
    delay(10);
    mIsOn = digitalRead(mPin);
}

// returns true if state is changed
bool TSwitch::read()
{
    // not readable
    if( 255 == mPin)
        return true;

    bool isOn = digitalRead(mPin);
    bool stateChanged = isOn != mIsOn;
    mIsOn = isOn;
    return stateChanged;
}

void TSwitch::setTrigered(bool is)
{
    bool isOn = mIsNormalOn ?
                ( is  ? false : true) :
                ( is  ? true : false);

    if( isOn == mIsOn)
        return;

    mIsOn = isOn;
    gLog.debug( SF(TSwitch triggered) + SPACE + SD(static_cast<int>(mPin)) + SPACE + (mIsOn ? F(" ON") : F(" OFF")) );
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


