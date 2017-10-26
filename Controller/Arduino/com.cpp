#include "com.h"
#include "commands.h"

bool Com::update()
{
	if( available() )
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
	}

	return false;
}

void Com::sendCmd(Cmd cmd)
{
	mBuffer[0] = (char) cmd;
	sendBuffer();
}

void Com::sendError(Err err)
{
	mBuffer[0] = (char)Cmd::Error;
	mBuffer[1] = err;
	sendBuffer();
}

void Com::sendFloat(Cmd cmd, float f)
{
	mBuffer[0] = (char) cmd;
	setFloat(f);
	sendBuffer();
}

void Com::sendInt(Cmd cmd, int i)
{
	mBuffer[0] = (char) cmd;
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
