#ifndef SIMULATOR_H
#define SIMULATOR_H

#ifndef ARDUINO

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
#define ARDUINO 167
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

    int toInt() const;
    FLOAT toFloat() const;
    QString toQString() const{ return mString; }

    int length() const { return mString.length(); }

    void toUpperCase();
    void replace(char what, char with);

    static int baseFromNumberType(StringNumberType type);
    char* data()
    {
        mLocalStr = mString.toLocal8Bit();
        mLocalStr.append(1, 0);
        return mLocalStr.data();
    }

    const char* c_str() { return data(); }

    String substring(uint left, uint right) const;
    int indexOf(char ch) const;
    void trim(void);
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
    SoftwareSerial(byte rx, byte tx);
    void begin(uint baudRate, SerialParams* params = nullptr);
    uint available();
    char read();
	void write(const char* buf, uint len);

    virtual void print (const String& str, bool isError = false);
    virtual void println(const String &str, bool isError = false);

    void send(QByteArray& ba);

    QByteArray& buffer(){ return mBuffer; }

    bool operator !();
    void flush();


	void inject(const QByteArray &a) { mBuffer.append(a); }
	void inject(const QString &str) { inject(str.toLatin1()); }

};

class SerialAT : public SoftwareSerial
{
    QString mCmd;
    void reply(const String& str);
    bool isCmd(const char* cmd);
public:
    void print (const String& str, bool isError = false);
    void println(const String &str, bool isError = false);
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


class DisplayWidget;
class Simulator
{
    QTime mStartTime;

public:

	Simulator();

    ulong millis();
    ulong micros();

    SoftwareSerial mSerials[SIM_SERIALS_COUNT];
    SimPin mPins[SIM_PINS_COUNT];

    void setup();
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

class WireI2C
{
    char mAvailable = -1;
public:
    void begin(){}
    void beginTransmission(int id) {}
    char endTransmission(){ return 1; }
    void requestFrom( int id, int second){}
    int available(){ return mAvailable;}
    void write(char ch){}
    char read(){return 0;}
    void send(char data){}
    char receive(){return 0;}
    void setAvailable(char num){ mAvailable = num; } // only for simulator
};
extern WireI2C Wire;

////////////////////////////////////////////////////////////////////////////////
// RTC emulator arduino due
////////////////////////////////////////////////////////////////////////////////
#define XTAL 1

class RTCDue
{
public:
     RTCDue(int v){}
     void begin(int src){}
     void setHours(int h){}
     void setMinutes(int m){}
     void setSeconds(int s){}
     void setDay(int d){}
     void setMonth(int mon){}
     void setYear(int y){}


     int getHours();
     int getMinutes();
     int getSeconds();
     int getDay();
     int getMonth();
     int getYear();
/*
     tm get();
     void set(const tm& t){}
*/
};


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
};

class EthernetClass
{
public:
	EthernetClass(){}
	void begin(uint8_t* mac, const IPAddress& ip){ }
	void begin(uint8_t* mac, const IPAddress& ip, const IPAddress& dns, const IPAddress& gw, const IPAddress& mask){ }
};

extern EthernetClass Ethernet;

class EthernetClient
{
public:
	EthernetClient(){}
	bool connect(IPAddress ip, uint16_t port){ return false; }
	uint8_t read(){ return 0; }
	void write(char* data, int count){ }
	bool available(){ return false; }
	void flush(){}
	bool connected(){ return false;}
	operator bool(){ return false; }
	void stop(){}
};

class EthernetServer
{
	EthernetClient mClient;
public:
	EthernetServer(uint16_t port) {}
	EthernetClient available(){ return mClient;}
	void begin(){ }
};

#endif // #ifdef SIMULATOR
#endif // SIMULATOR_H
