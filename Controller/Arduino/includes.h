#ifndef INCLUDES_H
#define INCLUDES_H

#ifdef __PC__
	#include <cstdint>
	#include "simulator.h"
	#define FLOAT float
#else
	#include <SPI.h>
    #include <Controllino.h> /* Usage of CONTROLLINO library allows you to use CONTROLLINO_xx aliases in your sketch. */
	#include <Ethernet.h>
    #include <SoftwareSerial.h>
    #define FLOAT double
#endif


#endif // INCLUDES_H


