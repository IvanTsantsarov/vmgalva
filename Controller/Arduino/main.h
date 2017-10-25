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
Crane gCrane;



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

	gCrane.x = 100;
	gCrane.y = 30;
}

void simulate()
{
	gCrane.x += (float)gCrane.dx * SIM_CRANE_VX;
	gCrane.y += (float)gCrane.dy * SIM_CRANE_VY;

	if( gCrane.x < 0.0f) gCrane.x = 0.0f;
	else
	if( gCrane.x > gCrane.maxx) gCrane.x = gCrane.maxx;

	if( gCrane.y < 0.0f) gCrane.y = 0.0f;
	else
	if( gCrane.y > gCrane.maxy) gCrane.y = gCrane.maxy;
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
			gCrane.dx = 1;
		break;
		case CraneMoveHM:
			gCrane.dx =-1;
		break;
		case CraneMoveVP:
			gCrane.dy = 1;
		break;
		case CraneMoveVM:
			gCrane.dy =-1;
		break;
		case CraneStopH:
			gCrane.dx =0;
		break;
		case CraneStopV:
			gCrane.dy =0;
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

	if( gIsHello )
	{
		sendFloat(Cmd::CraneH, gCrane.x);
		sendFloat(Cmd::CraneV, gCrane.y);
	}

	simulate();
}

#endif // MAIN_H
