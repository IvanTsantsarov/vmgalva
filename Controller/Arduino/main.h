#ifndef MAIN_H
#define MAIN_H

#ifndef ARDUINO
	#include <stdio.h>
	#include <cstdint>
#endif

#include "commands.h"

// use fixed buffer to avoid memory fragmentation
uint8_t gBuffer[BUFFER_SIZE] = {0};
int gBufferIndex = 0;
bool gIsReady = false;
unsigned long gTimeAlive;

void commandReady()
{
	Cmd cmd = (Cmd) gBuffer[0];

	// Do not accept commands until handshake
	if( !gIsReady && Hello != cmd )
		return;

	switch(cmd)
	{
		case Hello:
		{
			uint32_t result = ((uint32_t)gBuffer[1]) | (((uint32_t)gBuffer[2]) >> 8) | (((uint32_t)gBuffer[3]) >> 16) | (((uint32_t)gBuffer[4]) >> 24);
			if( HELLO == result )
				gIsReady = true;
		}
		break;
		case Alive:
		break;
		case Error:
		break;
		case CraneMoveHP:
		break;
		case CraneMoveHM:
		break;
		case CraneMoveVP:
		break;
		case CraneMoveVM:
		break;
		case CraneStopH:
		break;
		case CraneStopV:
		break;
		case CraneH:
		break;
		case CraneV:
		break;
	}

	gTimeAlive = millis() + ALIVE_TIMEOUT;
}


void setup()
{
	Serial.begin(BAUDRATE);
	while(!Serial);
}

void loop()
{
	if( Serial.available() )
	{
		while(Serial.available() )
		{
			gBuffer[gBufferIndex++] = (unsigned char) Serial.read();
			if( gBufferIndex >= BUFFER_SIZE )
			{
				commandReady();
				gBufferIndex = 0;
			}
		}
	}

	delay(10);

	//
	if( millis() > gTimeAlive )
		mIsRead = false;
}

#endif // MAIN_H
