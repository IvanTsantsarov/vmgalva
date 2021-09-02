#ifndef SIMULATOR_H
#define SIMULATOR_H

#ifdef __PC__

#pragma GCC diagnostic ignored "-Wunused-parameter"

// #include "pragmas.h"
typedef unsigned long ulong;
typedef unsigned int uint;
typedef unsigned char byte;
#define FLOAT float

#define MACHINE_DCMOTOR_RPM 1200

#include <QString>
#include <QTime>
#include <QTime>
#include <QThread>
#include <stdio.h>
#include <QTimer>

// version of the Arduino software platform
// #define ARDUINO 167 - this should not exist for Controllino
#define PROGMEM
#define F

#define FLOAT_PRECISION 5
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Types
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// TimerOne
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
typedef void (*FuncVoid)();

class TimerOne : public QObject
{
    Q_OBJECT

    QTimer mTimer;
    ulong mMicros = 0;
    FuncVoid mFunc = NULL;
public:
    void initialize(ulong micros);
    void attachInterrupt(FuncVoid func);
private slots:
    void onTime();

};

extern TimerOne Timer1;
*/

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// String
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

enum StringNumberType
{
    DEC = 1,
    HEX = 2
};

bool isAlphaNumeric( char ch );

#define SIM_STRING_CONSTRUCTOR_NUMBER(__type__) String( __type__ value, StringNumberType type = DEC ) { mString = QString("%1").arg(value, 0, baseFromNumberType(type)); }


class String
{
    QString mString;
    QByteArray mLocalStr;

public:
    String(){}
    String(const char *cstr) : mString(cstr) {}

    String(const String& str) : mString(str.mString) {}
    String(const QString& str) : mString(str) {}
    String(char ch) {mString.append(ch);}
    SIM_STRING_CONSTRUCTOR_NUMBER(byte)
    SIM_STRING_CONSTRUCTOR_NUMBER(long)
    SIM_STRING_CONSTRUCTOR_NUMBER(ulong)
    SIM_STRING_CONSTRUCTOR_NUMBER(int)
    SIM_STRING_CONSTRUCTOR_NUMBER(uint)
    String(FLOAT value, uint precision = FLOAT_PRECISION) { mString = QString( "%1").arg(value, 0, 'g', precision); }
    void reserve(uint ){}

    bool equals(const String& str, bool isCaseSensitive = true);
    inline char operator [](uint index) { return mString[index].toLatin1(); }

    String operator+(const String& str) const{ return String(mString + str.mString); }
    void operator +=(const String& str){ mString += str.mString; }
    bool operator ==(const String& str) const{ return mString == str.mString; }
    String operator +(const char str[]) const{ return String(mString + String(str).mString); }
    void operator =(const String& str){ mString = str.mString; }

    int toInt() const;
    FLOAT toFloat() const;
    QString toQString() const{ return mString; }

    int length() const { return mString.length(); }

    void toUpperCase();
    void replace(char what, char with);

    static int baseFromNumberType(StringNumberType type)
    {
        int base = 10;

        switch(type)
        {
        case DEC: base = 10; break;
        case HEX: base = 16; break;
        }

        return base;
    }
    char* data()
    {
        mLocalStr = mString.toLocal8Bit();
        mLocalStr.append('\0');
        return mLocalStr.data();
    }

    const char* c_str() { return data(); }

    String substring(uint left, uint right) const;
    int indexOf(char ch) const;
    void trim(void);
    void getBytes(char *buf, int len) const;
};

String operator+(const char str[], const String& strObj);


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Keypad
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define makeKeymap(__KEYS__) ((char*)__KEYS__)

class KeypadMatrix
{

public:
    char mKey = 0;
    KeypadMatrix( const byte* const keys, const byte* const rows, byte rowsCount, const byte* const cols,byte colsCount){ mKey = 0; }
    char getKey(){ return mKey; }
    void clearKey(){ mKey = 0; }
    void update(){}
    bool isPressed(char key){ return mKey == key; }
};

long round(float val);


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Serial
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <QSerialPort>
#include <QSerialPortInfo>

struct SerialParams;

class SoftwareSerial
{
protected:
    byte mPinRX, mPinTX;

    QByteArray mBuffer;

    QSerialPort mSerialPort;
	QSerialPortInfo mSerialPortInfo;
public:
    SoftwareSerial();
    virtual ~SoftwareSerial(){}
    SoftwareSerial(byte rx, byte tx);
    void begin(uint baudRate, SerialParams* params = nullptr);
    int available();
    char read();
	void write(const char* buf, uint len);

    virtual void print (const String& str, bool isError = false);
    virtual void println(const String &str, bool isError = false);

    void send(QByteArray& ba);

    QByteArray& buffer(){ return mBuffer; }

    bool operator !();
    operator bool();
    void flush();


	void inject(const QByteArray &a) { mBuffer.append(a); }
	void inject(const QString &str) { inject(str.toLatin1()); }
    void inject(const char* str) { inject(QString(str)); }

};

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Motor
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define STEPPER 0
#define CONTINUOUS -1

class HCMotor
{
    long mStepperSteps = 0;
    FLOAT mDCSpeed = 0.0;
    ulong mDCTurns = 0;

public:
    bool Init(){return true;}
    bool attach(int id, int type, int pin1, int pin2){ return true;}
    void DutyCycle(int id, int cycle){}
    void Direction(int id, bool dir){}
    void Steps(int id, int count);


    long getSteps(){ return mStepperSteps; }
    void update();

};

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// LiquidCrystal
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class LiquidCrystal
{

public:
    LiquidCrystal(byte rs, byte e, byte d4,  byte d5, byte d6, byte d7){}
    void begin(byte cols, byte cy){}
    void print(const char* text);
    void clear();
    void home();
    void setCursor(byte x, byte y);
    void createChar(byte index, byte data[]);
    void write(byte index);
};

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// DHT
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define DHT22 0

class DHT
{
    float mT, mH;
public:
    DHT(int pin, int type){}
    void begin(){}
    float readHumidity();
    float readTemperature();

    void setHumidity(float h){ mH = h; }
    void setTemperature(float t){ mT = t; }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Simulator
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define SIM_SERIALS_COUNT 11

void delay(uint milisec);


enum INTERRUPT_TYPE
{
    UP = 0,
    DOWN = 1,
    CHANGE = 2,
};


typedef void (*InterruptCallback)();
void attachInterrupt(byte interrupt, InterruptCallback func, INTERRUPT_TYPE type);

ulong millis();
ulong micros();

#define LOW 0
#define HIGH 1

#define INPUT 0
#define OUTPUT 1

struct SimPin
{
    FLOAT mValue;
    char mType = -1;
    inline bool isInput(){return mType == INPUT;}
    inline bool isOutput(){return mType == OUTPUT;}

    INTERRUPT_TYPE mInterruptType;
    InterruptCallback mOnIntrerrupt = NULL;
};


#undef A0
#undef A1
#undef A2
#undef A3
#undef A4
#undef A5
#undef A6
#undef A7
#undef A8
#undef A9
#undef A10
#undef A11
#undef A12
#undef A13
#undef A14
#undef A15
#undef A16
#undef A17
#undef A18
#undef A19
#undef A20


#define SIM_PINS_COUNT 128
#define SIM_PIN_ANALOG_OFFSET 64
#define A0 (SIM_PIN_ANALOG_OFFSET + 0)
#define A1 (SIM_PIN_ANALOG_OFFSET + 1)
#define A2 (SIM_PIN_ANALOG_OFFSET + 2)
#define A3 (SIM_PIN_ANALOG_OFFSET + 3)
#define A4 (SIM_PIN_ANALOG_OFFSET + 4)
#define A5 (SIM_PIN_ANALOG_OFFSET + 5)
#define A6 (SIM_PIN_ANALOG_OFFSET + 6)
#define A7 (SIM_PIN_ANALOG_OFFSET + 7)
#define A8 (SIM_PIN_ANALOG_OFFSET + 8)
#define A9 (SIM_PIN_ANALOG_OFFSET + 9)
#define A10 (SIM_PIN_ANALOG_OFFSET+ 10)
#define A11 (SIM_PIN_ANALOG_OFFSET+ 11)
#define A12 (SIM_PIN_ANALOG_OFFSET+ 12)
#define A13 (SIM_PIN_ANALOG_OFFSET+ 13)
#define A14 (SIM_PIN_ANALOG_OFFSET+ 14)
#define A15 (SIM_PIN_ANALOG_OFFSET+ 15)
#define A16 (SIM_PIN_ANALOG_OFFSET+ 16)


#define CONTROLLINO_R0 23
#define CONTROLLINO_R1 CONTROLLINO_R0 + 1
#define CONTROLLINO_R2 CONTROLLINO_R0 + 2
#define CONTROLLINO_R3 CONTROLLINO_R0 + 3
#define CONTROLLINO_R4 CONTROLLINO_R0 + 4
#define CONTROLLINO_R5 CONTROLLINO_R0 + 5
#define CONTROLLINO_R6 CONTROLLINO_R0 + 6
#define CONTROLLINO_R7 CONTROLLINO_R0 + 7
#define CONTROLLINO_R8 CONTROLLINO_R0 + 8
#define CONTROLLINO_R9 CONTROLLINO_R0 + 9

#define CONTROLLINO_A0 54
#define CONTROLLINO_A1 CONTROLLINO_A0 + 1
#define CONTROLLINO_A2 CONTROLLINO_A0 + 2
#define CONTROLLINO_A3 CONTROLLINO_A0 + 3
#define CONTROLLINO_A4 CONTROLLINO_A0 + 4
#define CONTROLLINO_A5 CONTROLLINO_A0 + 5
#define CONTROLLINO_A6 CONTROLLINO_A0 + 6
#define CONTROLLINO_A7 CONTROLLINO_A0 + 7
#define CONTROLLINO_A8 CONTROLLINO_A0 + 8
#define CONTROLLINO_A9 CONTROLLINO_A0 + 9
#define CONTROLLINO_A10 CONTROLLINO_A0 + 10
#define CONTROLLINO_A11 CONTROLLINO_A0 + 11
#define CONTROLLINO_A12 CONTROLLINO_A0 + 12
#define CONTROLLINO_A13 CONTROLLINO_A0 + 13
#define CONTROLLINO_A14 CONTROLLINO_A0 + 14
#define CONTROLLINO_A15 CONTROLLINO_A0 + 15
#define CONTROLLINO_A16 CONTROLLINO_A0 + 16
#define CONTROLLINO_A17 CONTROLLINO_A0 + 17
#define CONTROLLINO_A18 CONTROLLINO_A0 + 18
#define CONTROLLINO_A19 CONTROLLINO_A0 + 19

#define CONTROLLINO_D0 4
#define CONTROLLINO_D1 5
#define CONTROLLINO_D2 6
#define CONTROLLINO_D3 7
#define CONTROLLINO_D4 8
#define CONTROLLINO_D5 9
#define CONTROLLINO_D6 18
#define CONTROLLINO_D7 19





class DisplayWidget;
class QFile;
class Simulator
{
    QTime mStartTime;
    QFile* mStdOut = nullptr;

public:

	Simulator();
    ~Simulator();

    ulong millis();
    ulong micros();

    SoftwareSerial mSerials[SIM_SERIALS_COUNT];
    SimPin mPins[SIM_PINS_COUNT];

    void setup(uint8_t* ip = nullptr);
    void update();

    QImage& getDisplay();
    bool setPinValue(byte pin, float value)
    {
        if( pin >= SIM_PINS_COUNT )
            return false;
        mPins[pin].mValue = value;
        return true;
    }
};

extern Simulator* gSim;

#define Serial gSim->mSerials[0]
#define Serial1 gSim->mSerials[1]
#define Serial2 gSim->mSerials[2]
#define Serial3 gSim->mSerials[3]
#define Serial4 gSim->mSerials[4]
#define SerialUSB gSim->mSerials[10]

bool digitalRead(byte pin );
void digitalWrite(byte pin, bool val );

int analogRead(byte pin );
void analogWrite(byte pin, int val );

void pinMode(byte pin, byte type);

void pinValue(byte pin, byte value); // only for simulator


////////////////////////////////////////////////////////////////////////////////
/// Ethernet emulator Controllino Mega 2560
////////////////////////////////////////////////////////////////////////////////

class IPAddress
{
	uint8_t mAddr[4];
public:
	IPAddress(){ mAddr[0] = mAddr[1] = mAddr[2] = mAddr[3] = 0; }
	IPAddress(uint8_t o0, uint8_t o1, uint8_t o2, uint8_t o3){ mAddr[0] = o0; mAddr[1] = o1; mAddr[2] = o2; mAddr[3] = o3;}
	IPAddress(uint8_t* a){ mAddr[0] = a[0]; mAddr[1] = a[1]; mAddr[2] = a[2]; mAddr[3] = a[3]; }
    String toString();
    operator String(){ return toString(); }
    uint8_t operator []( int index){ return mAddr[index]; }
};


class EthernetClass
{
    friend class EthernetServer;

    IPAddress mIP;
public:
	EthernetClass(){}
	void begin(uint8_t* mac, const IPAddress& ip){ }
    void begin(uint8_t* mac, const IPAddress& ip, const IPAddress& dns, const IPAddress& gw, const IPAddress& mask);
    IPAddress localIP(){ return mIP; }
};

extern EthernetClass Ethernet;

class QTcpSocket;
class EthernetClient
{
    QTcpSocket* mSocket = nullptr;
    void clear();
public:
	EthernetClient(){}
    EthernetClient(QTcpSocket* socket){mSocket = socket;}
    ~EthernetClient();

    bool connect(IPAddress ip, uint16_t port);
    uint8_t read();
    void write(char* data, int count);
    bool available();
	void flush(){}
	bool connected(){ return false;}
    operator bool();
	void stop(){}
};

class QTcpServer;
class EthernetServer : public QObject
{
    Q_OBJECT

    QTcpServer* mServer = nullptr;
	EthernetClient mClient;
    uint16_t mPort;
public:
    EthernetServer(uint16_t port) {mPort = port;}
    ~EthernetServer();
    EthernetClient available();
    void begin();
protected slots:
    void onConnection();
};


//inline void Controllino_SwitchRS485DE(int state) { }
//inline void Controllino_SwitchRS485RE(int state){ }
inline void Controllino_RS485RxEnable(){}
inline void Controllino_RS485TxEnable(){}
inline void Controllino_RS485Init(){ }

#endif // #ifdef SIMULATOR
#endif // SIMULATOR_H


