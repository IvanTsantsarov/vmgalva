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

    // WARNING!FREE BUFFER MUST NOT BE USED ON PLC!!!
    // it will create mass fragmentation of the memory
    // and will cause crash!
    uint8_t* mFreeBuffer = nullptr;
    uint16_t mFreeBufferLen = 0;
    uint16_t mFreeBufferIndex = 0;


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
    virtual ~SCom();

    // two types of contructors per different types of protocols:
    // with a header or with a footer
    SCom(int bufferSize, uint8_t* header = nullptr, int len = 0 );
    SCom(uint8_t* footer, uint8_t footerLen, int bufferSize );

    void setByte(int index, uint8_t b) { mBuffer[index] = b;	}
    void setShort(int index, uint16_t v){ setValue<uint16_t>(v, index); }
    void setFloat(int index, FLOAT v){ setValue<FLOAT>(v, index); }
    void setInt(int index, long v){ setValue<long>(v, index); }

    uint8_t toByte(int index) { return mBuffer[index]; }
    uint8_t fromASCII(int index) { return mBuffer[index] - (uint8_t)'0'; }
    FLOAT toFloat(int index) { return toValue<FLOAT>(index);	}
    long toInt(int index) { return toValue<long>(index); }
    uint16_t toShort(int index){ return toValue<uint16_t>(index); }

    virtual int available() = 0;
    virtual char recieveChar() = 0;
    virtual void sendBuffer() = 0;
    virtual void flush() = 0;

    virtual bool update();

    int bufferLen(){ return mBufferLen; }
    void restartBuffer(){ mBufferIndex = 0; }
    bool isReady(){ return mBufferLen && (0 == mBufferIndex); }

    void clear();


    uint32_t parseNumber(int byteIndex, int len);

    void freeBufferInit(uint16_t len);
    uint8_t* freeBuffer(){ return mFreeBuffer; }
    uint16_t freeBufferLen(){ return mFreeBufferLen; }
    bool freeBufferReady(){ return mFreeBufferLen < mFreeBufferLen; }
    void freeBufferRelease();
};



#endif // SCOM_H


