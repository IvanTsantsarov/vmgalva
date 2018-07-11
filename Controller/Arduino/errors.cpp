#include "errors.h"
#include "includes.h"


const char gErrStrings[(uint8_t)Err::Last][50] PROGMEM = { \
"Ok", \
"Wrong Hello",\
"Unknown command",\
"Crane disconnected",\
"Crane jammed in horiz move",\
"Crane jammed in vert move",\
"Pools disconnected",\
"Pool jamed",\
"Horiz laser no data",\
"Horiz laser wrong header",\
"Horiz laser weak signal",\
"Horiz laser packet checksum wrong"\
};


const char* errString(Err e)
{
	if( (uint8_t)e >= (uint8_t)Err::Last )
		return ("Error out of bounds");

	return gErrStrings[(uint8_t)e];
}
