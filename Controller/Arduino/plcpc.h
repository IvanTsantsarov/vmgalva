#ifndef PLCPC_H
#define PLCPC_H

#include "commands.h"
#include "scom.h"
#include "errors.h"

#define PLC_PC_VALUE_INDEX 2

class PlcPc : public SCom
{
	class ErrorLog
	{
		uint32_t mCount = 0;
		uint32_t mTime = 0;

	public:
		void inc()
		{
			mCount ++;
			mTime = millis();
		}

		uint32_t count(){ return mCount;}
		uint32_t before(){ return millis() - mTime;}
	};

	// ErrorLog mErrors[(uint8_t) Err::Last];
	void fillCmd(Cmd cmd, uint8_t index = 0);

public:
	PlcPc() : SCom(CMD_SIZE){}
    virtual ~PlcPc();

	inline Cmd cmd(){ return (Cmd) toByte(0); }
	inline int index(){ return (int) toByte(1); }
	inline Err error(){ return(Err) toByte(2);}
    inline const char* errorStr(bool isBg = true){ return "TODO: Call error string function here";}
	inline uint8_t errorSub(){ return toByte(3);}

	void sendCmd(Cmd cmd, uint8_t index = 0);
    void sendError(Err err, uint8_t index = 0, uint16_t subError = 0);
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
