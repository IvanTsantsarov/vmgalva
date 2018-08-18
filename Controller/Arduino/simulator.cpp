#ifndef ARDUINO

#define SIM_NO_DELAYS 1
#define DISPLAY_ROUND_RECT_RADIUS 2
#define DELAY_DISPLAY_PIXEL 1

#include <QVariant>
#include <QDebug>
#include <QIODevice>
#include <QDir>
#include <QLocale>

// #include "../displaywidget.h"
// #include "../mainwindow.h"


#include "simulator.h"
#include "serialport.h"
#include "main.h"


#define ASSERT(__true__, __msg__) { \
	   Q_ASSERT(__true__); \
   }

#define ASSERT_STR ASSERT

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// TimerOne
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
void TimerOne::initialize(ulong micros)
{
    mMicros = micros;
}

void TimerOne::attachInterrupt(FuncVoid func)
{
    mFunc = func;
    mTimer.connect(&mTimer, SIGNAL(timeout()), this, SLOT(onTime()));
    mTimer.start(1);
}

void TimerOne::onTime()
{
    if( mFunc )
        mFunc();
}

// TimerOne Timer1;
*/

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Simulator
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

Simulator* gSim = nullptr;

Simulator::Simulator()
{
    mStartTime = QTime::currentTime();
    QLocale::setDefault(QLocale::c());
}

ulong Simulator::millis()
{
     return mStartTime.msecsTo(QTime::currentTime());
}

ulong Simulator::micros()
{
    return millis() * 1000;
}

void Simulator::setup()
{
    QString str = QString("Current dir: %1\n").arg(QDir::currentPath()) ;
    printf(str.toLocal8Bit().data(), "%s");
    ::setup();
}

void Simulator::update()
{
	::loop();
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// String
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int String::baseFromNumberType(StringNumberType type)
{
    int base = 10;

    switch(type)
    {
    case DEC: base = 10; break;
    case HEX: base = 16; break;
    }

    return base;
}

String String::substring(uint left, uint right) const
{
    return String(mString.mid(left, right - left));
}

int String::indexOf(char ch) const
{
    return mString.indexOf(ch);
}

void String::trim()
{
    mString = mString.trimmed();
}



bool String::equals(const String &str, bool isCaseSensitive)
{
    return mString.compare(str.mString, isCaseSensitive ? Qt::CaseInsensitive : Qt::CaseInsensitive) == 0;
}


String operator+(const char str[], const String &strObj)
{
    String s(str);
    return s + strObj;
}


int String::toInt() const
{
    return QVariant(mString).toInt();
}

FLOAT String::toFloat() const
{
    return QVariant(mString).toFloat();
}

void String::toUpperCase()
{
    mString = mString.toUpper();
}

void String::replace(char what, char with)
{
    mString.replace( what, with);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Pins
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void delay(uint milisec)
{
#ifndef SIM_NO_DELAYS
    QThread::msleep(milisec);
#endif
}

void checkPinReadWrite(byte pin, bool isRead)
{
    ASSERT(gSim->mPins[pin].mType >= 0, QString("Pin %1 not configured for INPUT/OUTPUT and read/write operation occured!").arg(pin) );
    if( gSim->mPins[pin].isInput() )
    {
        ASSERT(isRead, QString("Pin %1 is INPUT and attempt to READ from it!").arg(pin));
    }
    else
    {
        ASSERT(!isRead, QString("Pin %1 is OUTPUT and attempt to WRITE in it!").arg(pin));
    }
}

#define SIM_CHECK_PIN_RANGE(__pin__) Q_ASSERT( (__pin__ > 0) && (__pin__ < SIM_PINS_COUNT) )


bool digitalRead(byte pin)
{
    SIM_CHECK_PIN_RANGE(pin);
    checkPinReadWrite(pin, true);
    return gSim->mPins[pin].mValue > 0.5f;
}

int analogRead(byte pin)
{
    SIM_CHECK_PIN_RANGE(pin);
    checkPinReadWrite(pin, true);
    return gSim->mPins[pin].mValue * 1024;
}

void digitalWrite(byte pin, bool val)
{
    SIM_CHECK_PIN_RANGE(pin);
    checkPinReadWrite(pin, false);

    SimPin& p = gSim->mPins[pin];
    if( val != p.mValue && p.mOnIntrerrupt )
    {
        p.mValue = val ? 1.0f : 0;
        p.mOnIntrerrupt();
    }else
        p.mValue = val ? 1.0f : 0;
}

void analogWrite(byte pin, int val)
{
    SIM_CHECK_PIN_RANGE(pin);
    checkPinReadWrite(pin, false);

    SimPin& p = gSim->mPins[pin];
    if( val != p.mValue && p.mOnIntrerrupt )
    {
        p.mValue = (FLOAT)val / 1024.0f;
        p.mOnIntrerrupt();
    }else
        p.mValue = (FLOAT)val / 1024.0f;
}


void pinMode(byte pin, quint8 type)
{
    SIM_CHECK_PIN_RANGE(pin);
    gSim->mPins[pin].mType = type;
}

void pinValue(byte pin, byte value)
{
    SIM_CHECK_PIN_RANGE(pin);
    gSim->mPins[pin].mValue = value;
}

bool isAlphaNumeric(char ch)
{
    return isalnum(ch);
}

void attachInterrupt(byte interrupt, InterruptCallback func, INTERRUPT_TYPE type)
{
    byte pin = interrupt;

    switch(interrupt)
    {
    case 0: pin = 2; break;
    case 1: pin = 3; break;
    case 2: pin = 21; break;
    case 3: pin = 20; break;
    case 4: pin = 19; break;
    case 5: pin = 18; break;
    }

    SIM_CHECK_PIN_RANGE(pin);

    gSim->mPins[pin].mOnIntrerrupt = func;
    gSim->mPins[pin].mInterruptType = type;
}

ulong micros()
{
    return gSim->micros();
}

ulong millis()
{
    return gSim->millis();
}

long round(float val)
{
    return qRound(val);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Serial port emulation
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int SoftwareSerial::available()
{
    if( mSerialPort.isOpen() )
        return mSerialPort.bytesAvailable();

    return mBuffer.length();
}

SoftwareSerial::SoftwareSerial()
{
    mPinRX = 255;
    mPinTX = 255;
}

SoftwareSerial::SoftwareSerial(quint8 rx, quint8 tx)
{
    mPinRX = rx;
    mPinTX = tx;
}

void SoftwareSerial::begin(uint baudRate, SerialParams* params)
{
    if( !params || !params->mName.length() )
		return;

	QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();
	foreach(QSerialPortInfo info, ports )
	{
        if( info.portName() == params->mName.toQString() )
		{
			mSerialPortInfo = info;
			break;
		}
	}

	if( mSerialPortInfo.isNull() )
	{
        qDebug() << QString("SoftwareSerial: Port '%1' not found!").arg(params->mName.toQString());
		return;
	}

    mSerialPort.setPort(mSerialPortInfo);
    mSerialPort.setDataBits( (QSerialPort::DataBits) params->mDataBits );
    mSerialPort.setFlowControl( (QSerialPort::FlowControl) params->mFC );
    mSerialPort.setStopBits( (QSerialPort::StopBits) params->mStopBits );
    mSerialPort.setParity((QSerialPort::Parity) params->mParity);
	mSerialPort.setBaudRate(baudRate);

	if( mSerialPort.open(QIODevice::ReadWrite))
		qDebug() << QString("SoftwareSerial: Port %1 opened!").arg(mSerialPortInfo.portName());
	else
		qDebug() << QString("SoftwareSerial: Port %1 error opening!").arg(mSerialPortInfo.portName());

}



char SoftwareSerial::read()
{
    if( mSerialPort.isOpen())
    {
        char ch = 0;
        mSerialPort.read(&ch, 1);
        return ch;
    }

    if( !mBuffer.length() )
        return 0;

    char ch = mBuffer[0];
    mBuffer.remove(0, 1);
    return ch;
}

void SoftwareSerial::write(const char* buf, uint len)
{
    if( mSerialPort.isOpen()  )
    {
        mSerialPort.write(buf, len);
        return;
    }

    mBuffer.append(buf, len);
}


void SoftwareSerial::print(const String& str, bool isError)
{
    String ps = str;
    if( isError)
    {
        fprintf(stderr, "%s", ps.data());
        fflush(stderr);
    }
    else
    {
        fprintf(stdout, "%s", ps.data());
        fflush(stdout);
    }

	if( mSerialPort.isOpen())
		write(ps.data(), ps.length());

}


void SoftwareSerial::flush()
{
    mSerialPort.flush();
}

void SoftwareSerial::println(const String& str, bool isError)
{
    String strNew = str + String("\n");
    print(strNew, isError);
}

void SoftwareSerial::send(QByteArray &ba)
{
    mBuffer.append(ba);
}

bool SoftwareSerial::operator !()
{
    return false;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// SerialAT
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void SerialAT::reply(const String &str)
{
    mCmd = str.toQString();

    if( isCmd("AT+CIFSR"))
    {

        mBuffer.append("+CIFSR:STAIP,\"127.0.0.1\"\n\
                       +CIFSR:STAMAC,\"00:00:00:00:00:00\"\n\
                       OK");
    }else
    if( isCmd("AT"))
    {
        mBuffer.append("OK");
    }else
    if( isCmd("AT"))
    {
        mBuffer.append("OK");
    }else
    if( isCmd("AT"))
    {
        mBuffer.append("OK");
    }else
    if( isCmd("AT"))
    {
        mBuffer.append("OK");
    }else
    if( isCmd("AT"))
    {
        mBuffer.append("OK");
    }else
    if( isCmd("AT"))
    {
        mBuffer.append("OK");
    }else
    {
        mBuffer.append("OK");
    };

}

bool SerialAT::isCmd(const char *cmd)
{
    return 0 == mCmd.indexOf(cmd);
}

void SerialAT::print(const String &str, bool isError)
{
    SoftwareSerial::print(str, isError);

    if( !isError)
        reply(str);
}

void SerialAT::println(const String &str, bool isError)
{
    SoftwareSerial::println(str, isError);
    if( !isError)
        reply(str);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Matrix keypad
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// LiquidCrystal
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Others
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HCMotor::Steps(int id, int count)
{
    mStepperSteps += count;
//    if(mStepperSteps > gMachine.mStepperRevolution)
//    {
//        mStepperSteps -= gMachine.mStepperRevolution;
//    }
}

WireI2C Wire;

float DHT::readHumidity()
{
    return mH;
}

float DHT::readTemperature()
{
    return mT;
}



////////////////////////////////////////////////////////////////////////////////
/// RTC emulator arduino due
////////////////////////////////////////////////////////////////////////////////


#include <QDateTime>

int RTCDue::getHours()
{
    return QTime::currentTime().hour();
}

int RTCDue::getMinutes()
{
    return QTime::currentTime().minute();
}

int RTCDue::getSeconds()
{
    return QTime::currentTime().second();
}

int RTCDue::getDay()
{
    return QDate::currentDate().day();
}

int RTCDue::getMonth()
{
    return QDate::currentDate().month();
}

int RTCDue::getYear()
{
    return QDate::currentDate().year();
}

////////////////////////////////////////////////////////////////////////////////
/// Ethernet emulator Controllino Mega 2560
////////////////////////////////////////////////////////////////////////////////

EthernetClass Ethernet;

#endif // SIMULATOR

