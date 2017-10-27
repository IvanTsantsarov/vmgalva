#ifndef COM_H
#define COM_H

#include "commands.h"

class Com
{
protected:
	char mBuffer[CMD_SIZE] = {0};
	int mBufferIndex = 0;

	template<typename T>
	T toValue()
	{
		T v;
		((char*)&v)[0] = mBuffer[1];
		((char*)&v)[1] = mBuffer[2];
		((char*)&v)[2] = mBuffer[3];
		((char*)&v)[3] = mBuffer[4];
		return v;
	}

	template<typename T>
	void setValue(T v)
	{
		mBuffer[1] = ((char*)&v)[0];
		mBuffer[2] = ((char*)&v)[1];
		mBuffer[3] = ((char*)&v)[2];
		mBuffer[4] = ((char*)&v)[3];
	}

public:
	float toFloat() { return toValue<float>();	}
	int toInt() { return toValue<int>(); }
	void setFloat(float v){ setValue<float>(v); }
	void setInt(int v){ setValue<int>(v); }

	bool update();
	char operator [](unsigned char index){ return mBuffer[index]; }

	virtual int available() = 0;
	virtual char recieveChar() = 0;
	virtual void sendBuffer() = 0;
	virtual void flush() = 0;


	void sendCmd(Cmd cmd);
	void sendError(Err err);
	void sendFloat(Cmd cmd, float f);
	void sendInt(Cmd cmd, int i);
	void sendHello();
	bool isHello();

	Cmd cmd(){ return (Cmd) mBuffer[0]; }
};

#endif // COM_H
