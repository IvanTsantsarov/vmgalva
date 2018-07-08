#include "plcpc.h"
#include "commands.h"

bool PlcPc::update()
{
	while(available() )
	{
		mBuffer[mBufferIndex++] = recieveChar();
		if( mBufferIndex >= CMD_SIZE )
		{
			mBufferIndex = 0;
			return true;
		}
	}

	return false;
}

void PlcPc::sendCmd(Cmd cmd, unsigned char index)
{
	mBuffer[0] = (char) cmd;
	mBuffer[1] = index;
	sendBuffer();
}

void PlcPc::sendError(Err err, unsigned char index)
{
	mBuffer[0] = (char)Cmd::Error;
	mBuffer[1] = index;
	mBuffer[2] = (char)err;
	sendBuffer();
}



void PlcPc::sendFloat(Cmd cmd, FLOAT f, unsigned char index)
{
	mBuffer[0] = (char) cmd;
	mBuffer[1] = index;
	setFloat(f);
	sendBuffer();
}

void PlcPc::sendInt(Cmd cmd, long i, unsigned char index)
{
	mBuffer[0] = (char) cmd;
	mBuffer[1] = index;
	setInt(i);
	sendBuffer();
}

void PlcPc::sendHello()
{
	mBuffer[0] = (char)Cmd::Hello;
	setInt(HELLO);
	sendBuffer();
}

bool PlcPc::isHello()
{
	return (cmd() == Cmd::Hello) && (toInt() == HELLO);
}

void PlcPc::sendVersion(char major, char minor)
{
	mBuffer[0] = (char)Cmd::Version;
	mBuffer[1] = major;
	mBuffer[2] = minor;
}

unsigned char PlcPc::getVersionMajor()
{
	return (unsigned char) mBuffer[1];
}

unsigned char PlcPc::getVersionMinor()
{
	return (unsigned char) mBuffer[2];
}

void PlcPc::removeCommand()
{
	mBufferIndex -= CMD_SIZE;
	if( 0 > mBufferIndex )
		mBufferIndex = 0;
}
