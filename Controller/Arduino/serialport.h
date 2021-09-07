#ifndef SERIALPORT_H
#define SERIALPORT_H

#include "includes.h"
#include "defines.h"
#include "scom.h"
#include "commands.h"

class EtherPort;

#define SERIAL_PORTS_COUNT 4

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
    SerialType mSerialType = SerialType::Invalid;
    uint32_t mBaudRateReal = 0;
    uint8_t mIndex = 255;
    uint8_t mRx = 0, mTx = 0;
    SoftwareSerial* mSS = nullptr;
    static bool mUsed[SERIAL_PORTS_COUNT];

    // For not full duplex communications:
    // if read is enabled then write is disabled and vice versa
    void enableRead();
    void enableWrite();


    void begin(SerialBaudrate baudrate);

#ifdef __PC__
    virtual SerialParams* bitParams();
#else
    virtual unsigned int bitParams();
#endif

    EtherPort* mEth = nullptr;
    uint8_t mSpyBuffer[CMD_SIZE-1];
    int8_t mSpyBufferIndex = -1; // -1: disabled buffering
public:

    static void clearAll();

    SerialPort(int bufferSize = 0, uint8_t* header = nullptr, int headerLen = 0 );
    SerialPort(uint8_t* footer, uint8_t footerLen, int bufferSize);

    void setupNormal(uint8_t index, SerialBaudrate baudrate);
    void setupSoftware( uint8_t rx, uint8_t tx, SerialBaudrate baudrate );
    void setupRS485(uint8_t index, SerialBaudrate baudrate);

    inline bool isNormal(){ return SerialType::Normal == mSerialType; }
    inline bool isSofware(){ return SerialType::Software == mSerialType; }
    inline bool isRS485(){ return SerialType::RS485 == mSerialType; }

    int available();
	char recieveChar();
    virtual void sendBuffer();
	void print(const String& str);
	void println(const String& str);
	void flush();
	virtual bool update(){ return SCom::update(); }
	String stringHex();
    String string();
    String portSettingsString();

    bool waitForRead(unsigned long msec, unsigned long msecStep = 10);

    void enableSpy(EtherPort* eth);
    void disableSpy();
    inline bool isSpy(){ return mSpyBufferIndex >= 0; }
};


#endif // SERIALPORT_H


