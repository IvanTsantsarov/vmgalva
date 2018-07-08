#include "plcpc.h"
#include "commands.h"


void PlcPc::fillCmd(Cmd cmd, unsigned char index)
{
	setByte(0, (char) cmd);
	setByte(1, index);
}

void PlcPc::sendCmd(Cmd cmd, unsigned char index)
{
	fillCmd( cmd, index);
	sendBuffer();
}

void PlcPc::sendError(Err err, unsigned char index)
{
	fillCmd( Cmd::Error, index);
	setByte(2, (char)err);
	sendBuffer();
}



void PlcPc::sendFloat(Cmd cmd, FLOAT f, unsigned char index)
{
	fillCmd(cmd, index);
	setFloat(f, PLC_PC_VALUE_INDEX);
	sendBuffer();
}

void PlcPc::sendInt(Cmd cmd, long i, unsigned char index)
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

