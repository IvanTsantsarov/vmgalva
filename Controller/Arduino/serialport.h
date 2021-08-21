#ifndef SERIALPORT_H
#define SERIALPORT_H

#include "includes.h"
#include "defines.h"
#include "scom.h"

struct SerialParams
{
    enum struct DataBits {
        Data5 = 5,
        Data6 = 6,
        Data7 = 7,
        Data8 = 8,
        Unknown = -1
    };


    enum struct Parity {
        No = 0,
        Even = 2,
        Odd = 3,
        Space = 4,
        Mark = 5,
        Unknown = -1
    };


    enum struct StopBits {
        One = 1,
        OneAndHalf = 3,
        Two = 2,
        Unknown = -1
    };


    enum struct FlowControl {
        No,
        HW,
        SW,
        Unknown = -1
    };

    String mName;
    Parity mParity = Parity::No;
    FlowControl mFC = FlowControl::No;
    DataBits mDataBits = DataBits::Data7;
    StopBits mStopBits = StopBits::One;
};


class SerialPort : public SCom
{
	uint8_t mIndex = 0;
    SoftwareSerial* mSS = nullptr;

    enum SerialType
    {
        Invalid = -1,
        Normal = 0,
        RS485,
        Software
    };

    SerialType mSerialType = SerialType::Invalid;

    void setReadMode485(bool isRead);

public:

    SerialPort(uint8_t index, int bufferSize = 0, uint8_t* header = nullptr, int headerLen = 0 );
    SerialPort(uint8_t index, uint8_t* footer, uint8_t footerLen, int bufferSize);

#ifdef __PC__
    void begin(uint32_t baudrate = BAUDRATE, SerialParams *params = nullptr);
#else
    void begin(uint32_t baudrate = BAUDRATE, unsigned int params = SERIAL_8N1 );
#endif
    void enable485();
    void enableSoftwareSerial(uint8_t rx, uint8_t tx);

    int available();
	char recieveChar();
    virtual void sendBuffer();
	void print(const String& str);
	void println(const String& str);
	void flush();
	virtual bool update(){ return SCom::update(); }
	String stringHex();
    String string();

    bool waitForRead(unsigned long msec, unsigned long msecStep = 10);
};


#endif // SERIALPORT_H


