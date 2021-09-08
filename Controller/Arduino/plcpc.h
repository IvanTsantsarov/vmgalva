#ifndef PLCPC_H
#define PLCPC_H

#include "commands.h"
#include "scom.h"
#include "device.h"
#include "errors.h"


#define PLC_PC_VALUE_INDEX 2
#define PLC_PC_DEVICE_INDEX 5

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
            mTime = static_cast<uint32_t>(millis());
		}

		uint32_t count(){ return mCount;}
        uint32_t before(){ return static_cast<uint32_t>(millis()) - mTime;}
	};

	// ErrorLog mErrors[(uint8_t) Err::Last];
    void fillCmd(Cmd cmd, uint8_t index );

public:
	PlcPc() : SCom(CMD_SIZE){}
    virtual ~PlcPc();

    inline Cmd cmd(){ return static_cast<Cmd>(toByte(0)); }
    inline int index(){ return static_cast<int>(toByte(1)); }
    inline Err error(){ return static_cast<Err>(toByte(2));}
	inline uint8_t errorSub(){ return toByte(3);}

    void sendCmd(Cmd cmd, uint8_t index);
    void sendError(Err err, uint8_t index, uint16_t subError = 0, Device::Type dev = Device::Type::None);
    void sendFloat(Cmd cmd, FLOAT f, uint8_t index);
    void sendInt(Cmd cmd, long i, uint8_t index);
    void sendShort(Cmd cmd, uint16_t s, uint8_t index);
    void sendBool(Cmd cmd, bool b, uint8_t index);
    void sendByte(Cmd cmd, uint8_t b, uint8_t index);
    void sendHello();
    void sendPause(bool is);
	bool isHello();
    bool isError() { return Cmd::Error == cmd();	}
	void sendVersion(char major, char minor);
	uint8_t getVersionMajor();
	uint8_t getVersionMinor();
	float getVersion();

    void sendAlive();

    Device::Type device(){ return static_cast<Device::Type>(SCom::toShort(PLC_PC_DEVICE_INDEX)); }


	// overwrite SCom members
    FLOAT toFloat(int index = PLC_PC_VALUE_INDEX) { return SCom::toFloat(index);	}
    uint16_t toShort(int index = PLC_PC_VALUE_INDEX) { return SCom::toShort(index); }
    long toInt(int index = PLC_PC_VALUE_INDEX) { return SCom::toInt(index); }
    bool toBool(int index = PLC_PC_VALUE_INDEX) { return static_cast<bool>(SCom::toByte(index)); }

	void removeCommand(){ restartBuffer(); }
};

#endif // PLCPC_H


