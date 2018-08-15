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
"Horiz laser no device id",\
"Horiz laser protocol",\
"Horiz laser buffer length",\
"Horiz laser wrong device id",\
"Horiz laser sub error",\
"Vert laser no data",\
"Vert laser wrong header",\
"Vert laser weak signal",\
"Vert laser strong signal",\
"Vert laser data is unrelaible",\
"Vert laser packet checksum wrong"\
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
"Хориз. лазер няма ID",\
"Хориз. лазер протокол за комуникация",\
"Хориз. лазер дължина на буфер",\
"Хориз. лазер грешно ID",\
"Хориз. лазер специфична грешка",\
"Верт. лазер няма данни",\
"Верт. лазер грешен хедър",\
"Верт. лазер слаб сигнал",\
"Верт. лазер силен сигнал",\
"Верт. лазер съмнителни данни",\
"Верт. лазер грешна чексума"\
};


const char* errString(Err e, bool isBg)
{
	if( (uint8_t)e >= (uint8_t)Err::Last )
		return ("Error out of bounds");

	return (isBg ? gErrStringsBG[(uint8_t)e] : gErrStrings[(uint8_t)e]);
}
