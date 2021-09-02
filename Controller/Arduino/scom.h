#ifndef SCOM_H
#define SCOM_H

#include "includes.h"

enum SerialType
{
    Invalid = -1,
    Normal = 0, // with provided index: Serial1, Serial2, Serial3 etc...
    Software,   // wtih provided rx, tx pin number
    RS485
};

enum SerialBaudrate {
    _9600 = 0,
    _14400,
    _19200,
    _38400,
    _57600,
    _115200,
    _128000,
    _256000
};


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

    static uint32_t getBaudrate(SerialBaudrate br){

        switch(br) {
        case SerialBaudrate::_9600: return 9600;
        case SerialBaudrate::_14400: return 14400;
        case SerialBaudrate::_19200: return 19200;
        case SerialBaudrate::_38400: return 38400;
        case SerialBaudrate::_57600: return 57600;
        case SerialBaudrate::_115200: return 115200;
        case SerialBaudrate::_128000: return 128000;
        case SerialBaudrate::_256000: return 256000;
        }

        return 0;
    }

    static const String getTypeName(SerialType type) {
        switch(type) {
        case SerialType::Invalid: return String(F("Invalid"));
        case SerialType::Normal: return String(F("Normal"));
        case SerialType::RS485: return String(F("RS485"));
        case SerialType::Software:  return String(F("Software"));
        }

        return String(F("Unknown"));
    }

    void setByte(int index, uint8_t b) { mBuffer[index] = b;	}
    void setShort(int index, uint16_t v){ setValue<uint16_t>(v, index); }
    void setFloat(int index, FLOAT v){ setValue<FLOAT>(v, index); }
    void setInt(int index, long v){ setValue<long>(v, index); }

    uint8_t toByte(int index) { return mBuffer[index]; }
    uint8_t fromASCII(int index) { return mBuffer[index] - (uint8_t)'0'; }
    FLOAT toFloat(int index) { return toValue<FLOAT>(index);	}
    long toInt(int index) { return toValue<long>(index); }
    uint16_t toShort(int index){ return toValue<uint16_t>(index); }
    String toString();

    virtual int available() = 0;
    virtual char recieveChar() = 0;
    virtual void sendBuffer() = 0;
    virtual void flush() = 0;

    virtual bool update();
    virtual bool updateSimple();

    int bufferLen(){ return mBufferLen; }
    void restartBuffer(){ mBufferIndex = 0; }
    bool isReady(){ return mBufferLen && (0 == mBufferIndex); }

    void clear();


    uint32_t parseNumber(int byteIndex, int len);

    void freeBufferInit(uint16_t len);
    uint8_t* freeBuffer(){ return mFreeBuffer; }
    uint16_t freeBufferLen(){ return mFreeBufferLen; }
    void freeBufferRelease();
    void inject(const char *txt, bool isReplace = false);
};



#endif // SCOM_H


