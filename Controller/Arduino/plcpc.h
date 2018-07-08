#ifndef PLCPC_H
#define PLCPC_H

#include "commands.h"

#ifdef __linux__
	#define FLOAT float
#else
	#define FLOAT double
#endif

class PlcPc
{
protected:
	char mBuffer[CMD_SIZE] = {0};
	int mBufferIndex = 0;

	template<typename T>
	T toValue()
	{
		T v = 0;
		((char*)&v)[0] = mBuffer[2];
		((char*)&v)[1] = mBuffer[3];
		((char*)&v)[2] = mBuffer[4];
		((char*)&v)[3] = mBuffer[5];
		return v;
	}

	template<typename T>
	void setValue(T v)
	{
		mBuffer[2] = ((char*)&v)[0];
		mBuffer[3] = ((char*)&v)[1];
		mBuffer[4] = ((char*)&v)[2];
		mBuffer[5] = ((char*)&v)[3];
	}

public:
	FLOAT toFloat() { return toValue<FLOAT>();	}
	long toInt() { return toValue<long>(); }
	void setFloat(FLOAT v){ setValue<FLOAT>(v); }
	void setInt(long v){ setValue<long>(v); }


	bool update();
	char operator [](unsigned char index){ return mBuffer[index]; }

	virtual int available() = 0;
	virtual char recieveChar() = 0;
	virtual void sendBuffer() = 0;
	virtual void flush() = 0;



	void sendCmd(Cmd cmd, unsigned char index = 0);
	void sendError(Err err, unsigned char index = 0);
	void sendFloat(Cmd cmd, FLOAT f, unsigned char index = 0);
	void sendInt(Cmd cmd, long i, unsigned char index = 0);
	void sendHello();
	bool isHello();
	bool isError() { return (char)Cmd::Error == mBuffer[0];	}
	void sendVersion(char major, char minor);
	unsigned char getVersionMajor();
	unsigned char getVersionMinor();

	inline Cmd cmd(){ return (Cmd) mBuffer[0]; }
	inline unsigned char index(){ return mBuffer[1]; }
	inline Err error(){ return(Err) mBuffer[2];}
	void removeCommand();
	bool isCmd(){ return mBufferIndex >= CMD_SIZE; }
	char value(unsigned char index){ return mBuffer[index]; }
};

#endif // PLCPC_H
