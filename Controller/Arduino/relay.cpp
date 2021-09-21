#include "relay.h"

Relay::Relay(int16_t index) :
    mIndex(index)
{
    pinMode(pin(), OUTPUT);
}

void Relay::reinit(int16_t index)
{
    mIndex = index;
    pinMode(pin(), OUTPUT);
}


void Relay::on(bool is)
{
    digitalWrite(pin(), is ? HIGH : LOW);
}

void Relay::off(bool is)
{
    digitalWrite(pin(), is ? LOW : HIGH);
}

bool Relay::isOn()
{
    return HIGH == digitalRead(pin());
}

void Relay::allOff()
{
    for( int i = 0; i < RELAYS_COUNT; i ++ )
        digitalWrite(i + CONTROLLINO_R0, LOW);
}



