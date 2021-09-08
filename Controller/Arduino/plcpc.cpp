#include "plcpc.h"
#include "commands.h"


void PlcPc::fillCmd(Cmd cmd, uint8_t index)
{
    setByte(0, static_cast<uint8_t>(cmd));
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
    setByte(2, static_cast<uint8_t>(err));
    setShort(3, subErr);
    setShort(PLC_PC_DEVICE_INDEX, static_cast<uint16_t>(dev));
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

void PlcPc::sendShort(Cmd cmd, uint16_t s, uint8_t index)
{
    fillCmd(cmd, index);
    setShort(PLC_PC_VALUE_INDEX, s);
    sendBuffer();
}

void PlcPc::sendBool(Cmd cmd, bool b, uint8_t index)
{
    fillCmd(cmd, index);
    setByte(PLC_PC_VALUE_INDEX, b);
    sendBuffer();
}

void PlcPc::sendByte(Cmd cmd, uint8_t b, uint8_t index)
{
    fillCmd(cmd, index);
    setByte(PLC_PC_VALUE_INDEX, b);
    sendBuffer();
}


void PlcPc::sendHello()
{
    fillCmd(Cmd::Hello, 0);
    setInt(PLC_PC_VALUE_INDEX, HELLO);
    sendBuffer();
}

void PlcPc::sendPause(bool is)
{
    fillCmd(Cmd::Pause, 0);
    setByte(PLC_PC_VALUE_INDEX, is);
    sendBuffer();
}

bool PlcPc::isHello()
{
    return (cmd() == Cmd::Hello) && (toInt() == HELLO);
}

void PlcPc::sendVersion(char major, char minor)
{
    fillCmd(Cmd::Version, 0);
    setByte(2, static_cast<uint8_t>(major));
    setByte(3, static_cast<uint8_t>(minor));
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
    float vm = static_cast<float>(getVersionMinor());
    return static_cast<float>(getVersionMajor()) + (vm < 10 ? vm/10.0f : vm/100.0f);
}

void PlcPc::sendAlive()
{
    sendCmd(Cmd::Alive, 0);
}



