#ifndef MAIN_H
#define MAIN_H

#include "controller.h"
#include "defines.h"
#include "includes.h"


void setup()
{
	gController.setup();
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


