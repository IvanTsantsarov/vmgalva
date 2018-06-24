#ifndef INCLUDES_H
#define INCLUDES_H

#ifdef __linux__
	#include <cstdint>
	#include "simulator.h"
#else
	#include <Arduino.h>
	#include <SPI.h>
	#include <Ethernet.h>
#endif


#endif // INCLUDES_H
