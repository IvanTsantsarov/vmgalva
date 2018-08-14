#include "errors.h"


#ifdef __linux__
	#define PROGMEM
	#include <cstdint>
#else
	#include "includes.h"
#endif


const char gErrStrings[(uint8_t)Err::Last][50] PROGMEM = { \
"Ok", \
"Wrong Hello",\
"Unknown command",\
"Crane disconnected",\
"Crane jammed in horiz move",\
"Crane jammed in vert move",\
"Pool disconnected",\
"Pool jamed",\
"Horiz laser no data",\
"Horiz laser wrong header",\
"Horiz laser weak signal",\
"Horiz laser strong signal",\
"Horiz laser data is unrelaible",\
"Horiz laser packet checksum wrong"\
};

const char gErrStringsBG[(uint8_t)Err::Last][80] PROGMEM = { \
"Без грешка", \
"Грешен поздрав",\
"Непозната грешка",\
"Манипулатора не е свързан",\
"Манипулатора заседна при хориз. движение",\
"Манипулатора заседна при верт. движение",\
"Връзката с ваната е прекъсната",\
"Ваната е заета",\
"Хориз. лазер няма данни",\
"Хориз. лазер грешен хедър",\
"Хориз. лазер слаб сигнал",\
"Хориз. лазер силен сигнал",\
"Хориз. лазер съмнителни данни",\
"Хориз. лазер грешна чексума"\
};


const char* errString(Err e, bool isBg)
{
	if( (uint8_t)e >= (uint8_t)Err::Last )
		return ("Error out of bounds");

	return (isBg ? gErrStringsBG[(uint8_t)e] : gErrStrings[(uint8_t)e]);
}
