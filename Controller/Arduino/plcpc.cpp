#include "plcpc.h"
#include "commands.h"


void PlcPc::fillCmd(Cmd cmd, uint8_t index)
{
	setByte(0, (char) cmd);
	setByte(1, index);
}

void PlcPc::sendCmd(Cmd cmd, uint8_t index)
{
	fillCmd( cmd, index);
	sendBuffer();
}

void PlcPc::sendError(Err err, uint8_t index, uint8_t subErr)
{
/*
	if( mErrors[(uint8_t)err].count() )
	{
		mErrors[(uint8_t)err].inc();
		return;
	}
*/

	fillCmd( Cmd::Error, index);
	setByte(2, (uint8_t) err);
	setByte(3, subErr);
	sendBuffer();
}



void PlcPc::sendFloat(Cmd cmd, FLOAT f, uint8_t index)
{
	fillCmd(cmd, index);
	setFloat(f, PLC_PC_VALUE_INDEX);
	sendBuffer();
}

void PlcPc::sendInt(Cmd cmd, long i, uint8_t index)
{
	fillCmd(cmd, index);
	setInt(i, PLC_PC_VALUE_INDEX);
	sendBuffer();
}

void PlcPc::sendHello()
{
	fillCmd(Cmd::Hello);
	setInt(HELLO, PLC_PC_VALUE_INDEX);
	sendBuffer();
}

bool PlcPc::isHello()
{
	return (cmd() == Cmd::Hello) && (toInt() == HELLO);
}

void PlcPc::sendVersion(char major, char minor)
{
	fillCmd(Cmd::Version);
	setByte(2, major);
	setByte(3, minor);
}

uint8_t PlcPc::getVersionMajor()
{
	return toByte(2);
}

uint8_t PlcPc::getVersionMinor()
{
	return toByte(3);
}

float PlcPc::getVersion()
{
	uint8_t vm = getVersionMinor();
	return (float)getVersionMajor() + (vm < 10 ? (float)vm/10.0f : (float)vm/100.0f);
}

