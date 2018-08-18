#ifndef SCOM_H
#define SCOM_H

#include "includes.h"

class SCom
{
	uint8_t* mBuffer = nullptr;
	int mBufferIndex = 0;
	int mBufferSize = 0;
	int mBufferLen = 0;

	uint8_t* mHeader = nullptr;
	int mHeaderLen = 0;
	int mHeaderIndex = 0;

	uint8_t* mFooter = nullptr;
	int mFooterLen = 0;
	int mFooterIndex = 0;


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
	int count(){ return mBufferSize; }
    virtual ~SCom(){ delete [] mBuffer; }


	SCom(int bufferSize, uint8_t* header = nullptr, int len = 0 ) :
		mBufferSize(bufferSize)
	{
		if( bufferSize )
			mBuffer = new uint8_t[bufferSize];

		mHeader = header;
		mHeaderLen = len;
	}

	SCom(uint8_t* footer, uint8_t footerLen, int bufferSize ) :
		mBufferSize(bufferSize)
	{
		if( bufferSize )
			mBuffer = new uint8_t[bufferSize];

		mFooter = footer;
		mFooterLen = footerLen;
	}


	void setByte(int index, uint8_t b) { mBuffer[index] = b;	}
    void setShort(uint16_t v, int index){ setValue<uint16_t>(v, index); }
	void setFloat(FLOAT v, int index){ setValue<FLOAT>(v, index); }
	void setInt(long v, int index){ setValue<long>(v, index); }

	uint8_t toByte(int index) { return mBuffer[index]; }
	uint8_t fromASCII(int index) { return mBuffer[index] - (uint8_t)'0'; }
	FLOAT toFloat(int index) { return toValue<FLOAT>(index);	}
	long toInt(int index) { return toValue<long>(index); }
	uint16_t toShort(int index){ return toValue<uint16_t>(index); }

	virtual int available() = 0;
	virtual char recieveChar() = 0;
	virtual void sendBuffer() = 0;
	virtual void flush() = 0;

	virtual bool update()
	{
		while(available() )
		{
			const char ch = recieveChar();

			// if header available
			if( mHeader && (mHeaderIndex < mHeaderLen) )
			{
				if( ch != mHeader[mHeaderIndex])
				{
					mHeaderIndex = 0;
					continue;
				}

				mHeaderIndex ++;
			}

			// if footer available
			if( mFooter && (mFooterIndex < mFooterLen) )
			{
				if( ch == mFooter[mFooterIndex])
				{
					mFooterIndex ++;
					if( mFooterIndex >= mFooterLen)
					{
						mBufferLen = mBufferIndex;
						mFooterIndex = 0;
						mBufferIndex = 0;
						return true;
					}
				}else
					mFooterIndex = 0;
			}


			if( mHeader || (mFooter && !mFooterIndex) )
			{
				mBuffer[mBufferIndex++] = ch;
				if( mBufferIndex >= mBufferSize )
				{
					mBufferIndex = 0;
					mHeaderIndex = 0;
					mFooterIndex = 0;
					return true;
				}
			}
		}

		return false;
	}

	int bufferLen(){ return mBufferLen; }
	void restartBuffer(){ mBufferIndex = 0; }
    bool isReady(){ return mBufferLen && (0 == mBufferIndex); }


};



#endif // SCOM_H
