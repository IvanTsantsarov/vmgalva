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

const char gErrStringsBG[(uint8_t)Err::Last][80] PROGMEM = { \
"Без грешка", \
"Грешен поздрав",\
"Непозната грешка",\
"Устройството няма ID",\
"Манипулатора не е свързан",\
"Манипулатора заседна при хориз. движение",\
"Манипулатора заседна при верт. движение",\
"Манипулатора не може да извърши операцията",\
"Връзката с ваната е прекъсната",\
"Ваната е заета",\
"Лазера не е открит",\
"Инициализация на лазер",\
"Протокола на лазер",\
"Чексумата на лазер",\
"Дължината на пакета на лазер",\
"ID на лазер",\
"Слаб сигнал от лазер",\
"Силен сигнал от лазер",\
"Некоректен лазер",\
"Специфична за модела лазер",\
"Няма сигнал от лазера",\
"Изтече времето за комуникация с лазера",\
"Крайният изкл. не съществува",\
"Едновреммено задействани крайни изкл.",\
"При инициализацията"
};


const char* errString(Err e, bool isBg)
{
	if( (uint8_t)e >= (uint8_t)Err::Last )
		return ("Error out of bounds");

	return (isBg ? gErrStringsBG[(uint8_t)e] : gErrStrings[(uint8_t)e]);
}


