#ifndef PLCPC_H
#define PLCPC_H

#include "commands.h"
#include "scom.h"

#define PLC_PC_VALUE_INDEX 2

class PlcPc : public SCom
{
	void fillCmd(Cmd cmd, uint8_t index = 0);

	Err mLastError = Err::Ok;

public:
	PlcPc() : SCom(CMD_SIZE){}

	inline Cmd cmd(){ return (Cmd) toByte(0); }
	inline int index(){ return (int) toByte(1); }
	inline Err error(){ return(Err) toByte(2);}
	inline uint8_t errorSub(){ return toByte(3);}

	void sendCmd(Cmd cmd, uint8_t index = 0);
	void sendError(Err err, uint8_t index = 0, uint8_t subError = 0);
	void sendFloat(Cmd cmd, FLOAT f, uint8_t index = 0);
	void sendInt(Cmd cmd, long i, uint8_t index = 0);
	void sendHello();
	bool isHello();
	bool isError() { return Cmd::Error == cmd();	}
	void sendVersion(char major, char minor);
	uint8_t getVersionMajor();
	uint8_t getVersionMinor();
	float getVersion();


	// overwrite SCom members
	FLOAT toFloat() { return SCom::toFloat(PLC_PC_VALUE_INDEX);	}
	long toInt() { return SCom::toInt(PLC_PC_VALUE_INDEX); }

	void removeCommand(){ restartBuffer(); }
};

#endif // PLCPC_H
