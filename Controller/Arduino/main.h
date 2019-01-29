#ifndef MAIN_H
#define MAIN_H

#include "controller.h"
#include "defines.h"
#include "includes.h"

#ifndef __PC__
uint8_t gIP[4];
#endif

extern uint8_t gIP[4];

void setup()
{
    gController.setup(gIP);
}

void loop()
{
    // update if no exit
    if( !gController.isExit() )
        gController.update();

if( LOOP_TIMEOUT )
    delay(LOOP_TIMEOUT);
}

#endif // MAIN_H


