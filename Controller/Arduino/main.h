#ifndef MAIN_H
#define MAIN_H

#include "controller.h"
#include "defines.h"
#include "includes.h"

// use fixed buffer to avoid memory fragmentation
Controller gController;

void setup()
{
	gController.setup();
}

void loop()
{
	gController.update();
if( LOOP_TIMEOUT )
    delay(LOOP_TIMEOUT);
}

#endif // MAIN_H


