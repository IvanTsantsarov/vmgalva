#ifndef MAIN_H
#define MAIN_H

#ifndef ARDUINO
	#include <cstdint>
#endif

#include "commands.h"

// use fixed buffer to avoid memory fragmentation
uint8_t gBuffer[CMD_SIZE] = {0};
int gBufferIndex = 0;
bool gIsReady = false;
unsigned long gTimeAlive;


struct Crane
{
	float x, y; // position can be only positive
	float maxx, maxy;
	char dx, dy; // direction -1, 0, 1
	Crane()
	{
		x = y = -1.0f;
		dx = dy = 0;
		maxx = CRANE_MAX_X;
		maxy = CRANE_MAX_Y;
	}
};
Crane mCrane;



void sendCmd(uint8_t cmd, uint8_t p0 = 0, uint8_t p1 = 0, uint8_t p2 = 0, uint8_t p3 = 0 )
{
	uint8_t buffer[CMD_SIZE] = { cmd, p0, p1, p2, p3 };
	Serial.write(buffer, CMD_SIZE);
}

void sendError(Err e)
{
	sendCmd(Error, e);
}

void sendValue(Cmd cmd, float value)
{
	uint8_t* p = (uint8_t*) &value;
	sendCmd(cmd, p[0], p[1], p[2], p[3] );
}

void sendHello()
{
	uint32_t hello = HELLO;
	uint8_t* p = (uint8_t*) &hello;
	sendCmd(Hello, p[0], p[1], p[2], p[3] );
}


void simulateStart()
{
	// send all pools started
	for( uint8_t i = 0; i < 26; i++)
		sendCmd(PoolStart, i);

	mCrane.x = 100;
	mCrane.y = 30;
}

void simulate()
{
	mCrane.x += (float)mCrane.dx * SIM_CRANE_VX;
	mCrane.y += (float)mCrane.dy * SIM_CRANE_VY;

	if( mCrane.x < 0.0f) mCrane.x = 0.0f;
	else
	if( mCrane.x > mCrane.maxx) mCrane.x = mCrane.maxx;

	if( mCrane.y < 0.0f) mCrane.y = 0.0f;
	else
	if( mCrane.y > mCrane.maxy) mCrane.y = mCrane.maxy;
}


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
			uint32_t result = ((uint32_t)gBuffer[1]) | (((uint32_t)gBuffer[2]) << 8) | (((uint32_t)gBuffer[3]) << 16) | (((uint32_t)gBuffer[4]) << 24);
			if( HELLO == result )
				gIsReady = true;

			sendHello(); // send back hello

			simulateStart();
		}
		break;
		case CraneMoveHP:
			mCrane.dx = 1;
		break;
		case CraneMoveHM:
			mCrane.dx =-1;
		break;
		case CraneMoveVP:
			mCrane.dy = 1;
		break;
		case CraneMoveVM:
			mCrane.dy =-1;
		break;
		case CraneStopH:
			mCrane.dx =0;
		break;
		case CraneStopV:
			mCrane.dy =0;
		break;
		default:
			sendError(UnknownCommand);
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
			if( gBufferIndex >= CMD_SIZE )
			{
				commandReady();
				gBufferIndex = 0;
			}
		}
	}

	delay(10);

	//
	if( millis() > gTimeAlive )
		gIsReady = false;

	simulate();
}

#endif // MAIN_H
