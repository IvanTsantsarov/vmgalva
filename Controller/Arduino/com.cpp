#include "com.h"
#include "commands.h"

#ifndef __linux__
	#include <Arduino.h>
#endif

bool Com::update()
{
	while(available() )
	{
		mBuffer[mBufferIndex++] = recieveChar();
#ifndef __linux__
		Serial.println(String(mBuffer[mBufferIndex-1]));
#endif
		if( mBufferIndex >= CMD_SIZE )
		{
#ifndef __linux__
		Serial.println("###");
#endif

			mBufferIndex = 0;
			return true;
		}
	}

	return false;
}

void Com::sendCmd(Cmd cmd, unsigned char index)
{
	mBuffer[0] = (char) cmd;
	mBuffer[1] = index;
	sendBuffer();
}

void Com::sendError(Err err, unsigned char index)
{
	mBuffer[0] = (char)Cmd::Error;
	mBuffer[1] = index;
	mBuffer[2] = (char)err;
	sendBuffer();
}



void Com::sendFloat(Cmd cmd, FLOAT f, unsigned char index)
{
	mBuffer[0] = (char) cmd;
	mBuffer[1] = index;
	setFloat(f);
	sendBuffer();
}

void Com::sendInt(Cmd cmd, long i, unsigned char index)
{
	mBuffer[0] = (char) cmd;
	mBuffer[1] = index;
	setInt(i);
	sendBuffer();
}

void Com::sendHello()
{
	mBuffer[0] = (char)Cmd::Hello;
	setInt(HELLO);
	sendBuffer();
}

bool Com::isHello()
{
	return (cmd() == Cmd::Hello) && (toInt() == HELLO);
}

void Com::sendVersion(char major, char minor)
{
	mBuffer[0] = (char)Cmd::Version;
	mBuffer[1] = major;
	mBuffer[2] = minor;
}

unsigned char Com::getVersionMajor()
{
	return (unsigned char) mBuffer[1];
}

unsigned char Com::getVersionMinor()
{
	return (unsigned char) mBuffer[2];
}

void Com::removeCommand()
{
	mBufferIndex -= CMD_SIZE;
	if( 0 > mBufferIndex )
		mBufferIndex = 0;
}
