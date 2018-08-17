#ifndef INCLUDES_H
#define INCLUDES_H

#ifdef __PC__
	#include <cstdint>
	#include "simulator.h"
	#define FLOAT float
#else
	#include <Arduino.h>
	#include <SPI.h>
	#include <Ethernet.h>
#define FLOAT double
#endif


#endif // INCLUDES_H
