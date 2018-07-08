#ifndef SCOM_H
#define SCOM_H

#include "includes.h"

class SCom
{
	uint8_t* mBuffer = nullptr;
	int mBufferIndex = 0;
	int mBufferSize = 0;

	// get value from buffer at specified index
	template<typename T>
	T toValue(int index)
	{
		T v = 0;
		for( int iv = 0; iv < (int)sizeof(T); iv++)
			((uint8_t*)&v)[iv] = mBuffer[iv+index];
		return v;
	}

	// write value into buffer at specified index
	template<typename T>
	void setValue(T v, int index)
	{
		for( int iv = 0; iv < (int)sizeof(T); iv ++)
			mBuffer[iv + index] = ((uint8_t*)&v)[iv];
	}

public:
	char operator [](uint8_t index){ return mBuffer[index]; }
	uint8_t* buffer(){ return mBuffer; }


	SCom(uint8_t bufferSize = 0) :
		mBufferSize(bufferSize)
	{
		if( bufferSize )
			mBuffer = new uint8_t[bufferSize];
	}


	void setByte(int index, uint8_t b) { mBuffer[index] = b;	}
	void setFloat(FLOAT v, int index){ setValue<FLOAT>(v, index); }
	void setInt(long v, int index){ setValue<long>(v, index); }

	uint8_t toByte(int index) { return mBuffer[index]; }
	FLOAT toFloat(int index) { return toValue<FLOAT>(index);	}
	long toInt(int index) { return toValue<long>(index); }

	virtual int available() = 0;
	virtual char recieveChar() = 0;
	virtual void sendBuffer() = 0;
	virtual void flush() = 0;

	bool update()
	{
		while(available() )
		{
			mBuffer[mBufferIndex++] = recieveChar();
			if( mBufferIndex >= mBufferSize )
			{
				mBufferIndex = 0;
				return true;
			}
		}

		return false;
	}

	void restartBuffer(){ mBufferIndex = 0; }
};


#endif // SCOM_H
