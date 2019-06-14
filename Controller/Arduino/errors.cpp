#include "errors.h"


#ifdef __PC__
	#define PROGMEM
	#include <cstdint>
#else
	#include "includes.h"
#endif


const char gErrStrings[(uint8_t)Err::Last][50] PROGMEM = { \
"Ok", \
"Wrong Hello",\
"Unknown command",\
"No id",\
"Crane disconnected",\
"Crane jammed in horiz move",\
"Crane jammed in vert move",\
"Crane operation timeout",\
"Pool disconnected",\
"Pool jamed",\
"Laser not found",\
"Laser init",\
"Laser protocol",\
"Laser checksum",\
"Laser data package length",\
"Laser device id",\
"Laser weak signal",\
"Laser strong signal",\
"Laser is unrelaible",\
"Laser specific",\
"Laser no signal",\
"Laser timeout",\
"T-Switch doesn't exist",\
"Multiple T-Switches",\
"Setup wrong"
};

const char* errString(Err e)
{
	if( (uint8_t)e >= (uint8_t)Err::Last )
		return ("Error out of bounds");

    return gErrStrings[(uint8_t)e];
}


