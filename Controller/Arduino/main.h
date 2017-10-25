#ifndef MAIN_H
#define MAIN_H

#ifndef ARDUINO
	#include <cstdint>
#endif

#include "commands.h"
#include "com.h"

// use fixed buffer to avoid memory fragmentation
char gBuffer[CMD_SIZE] = {0};
int gBufferIndex = 0;
bool gIsHello = false;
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



void sendCmd()
{
	Serial.write(gBuffer, CMD_SIZE);
}

void sendError(Err e)
{
	gBuffer[0] = (char)Error;
	gBuffer[1] = e;
	sendCmd();
}

void sendFloat(Cmd cmd, float value)
{
	gBuffer[0] = (char)cmd;
	Com::float2buff(value, gBuffer);
	sendCmd();
}

void sendInt(Cmd cmd, int value)
{
	gBuffer[0] = (char)cmd;
	Com::int2buff(value, gBuffer);
	sendCmd();
}

void sendHello()
{
	gBuffer[0] = Hello;
	Com::int2buff(HELLO, gBuffer);
	sendCmd();
}


void simulateStart()
{
	// send all pools started
	for( uint8_t i = 0; i < 26; i++)
		sendInt(PoolStart, i);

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
	if( !gIsHello && Hello != cmd )
	{
		Serial.println("No access!");
		return;
	}

	switch(cmd)
	{
		case Hello:
		{
			uint32_t result = Com::buff2int(gBuffer);
			if( HELLO != result )
				break;
			gIsHello = true;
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
		gIsHello = false;

	simulate();
}

#endif // MAIN_H
