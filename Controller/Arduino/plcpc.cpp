#include "plcpc.h"
#include "commands.h"


void PlcPc::fillCmd(Cmd cmd, uint8_t index)
{
	setByte(0, (char) cmd);
    setByte(1, index);
}

PlcPc::~PlcPc()
{

}

void PlcPc::sendCmd(Cmd cmd, uint8_t index)
{
	fillCmd( cmd, index);
	sendBuffer();
}

void PlcPc::sendError(Err err, uint8_t index, uint16_t subErr, Device::Type dev)
{
	fillCmd( Cmd::Error, index);
    setByte(2, (uint8_t) err);
    setShort(3, subErr);
    setShort(PLC_PC_DEVICE_INDEX, (short)dev);
	sendBuffer();
}

void PlcPc::sendFloat(Cmd cmd, FLOAT f, uint8_t index)
{
	fillCmd(cmd, index);
    setFloat(PLC_PC_VALUE_INDEX, f);
	sendBuffer();
}

void PlcPc::sendInt(Cmd cmd, long i, uint8_t index)
{
	fillCmd(cmd, index);
    setInt(PLC_PC_VALUE_INDEX, i);
    sendBuffer();
}

void PlcPc::sendBool(Cmd cmd, bool b, uint8_t index)
{
    fillCmd(cmd, index);
    setByte(PLC_PC_VALUE_INDEX, b);
    sendBuffer();
}

void PlcPc::sendHello()
{
	fillCmd(Cmd::Hello);
    setInt(PLC_PC_VALUE_INDEX, HELLO);
    sendBuffer();
}

void PlcPc::sendPause(bool is)
{
    fillCmd(Cmd::Pause);
    setByte(PLC_PC_VALUE_INDEX, is);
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

