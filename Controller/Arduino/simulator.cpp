#ifdef __PC__

// #define SIM_NO_DELAYS 1
#define DISPLAY_ROUND_RECT_RADIUS 2
#define DELAY_DISPLAY_PIXEL 1

// #define SIMULATOR_CHECK_READ_WRITE_PINS 1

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

    mStdOut = new QFile();
    mStdOut->open(stdout, QIODevice::ReadOnly);
}

Simulator::~Simulator()
{
    mStdOut->close();
    delete mStdOut;
}

ulong Simulator::millis()
{
     return static_cast<ulong>(mStartTime.msecsTo(QTime::currentTime()));
}

ulong Simulator::micros()
{
    return millis() * 1000;
}

void Simulator::setup(uint8_t *ip)
{
    QString str = QString("Current dir: %1\n").arg(QDir::currentPath()) ;
    printf("%s", str.toLocal8Bit().data());
    ::setup();
}

void Simulator::update()
{
	::loop();

    // read stdin and inject it in Serial0
    QByteArray ba = mStdOut->readAll();
    if( ba.size() )
        mSerials[0].inject(ba);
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

void String::getBytes(char *buf, int len) const
{
    int lenMax = mString.length();
    for( int i = 0; i < len; i ++)
    {
        if( i >= lenMax)
            return;
        buf[i] = mString[i].toLatin1();
    }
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
//    Serial.print("Delay="); // trash
//    Serial.println(milisec); // trash
#endif
}

void checkPinReadWrite(byte pin, bool isRead)
{
#ifdef SIMULATOR_CHECK_READ_WRITE_PINS
    ASSERT(gSim->mPins[pin].mType >= 0, QString("Pin %1 not configured for INPUT/OUTPUT and read/write operation occured!").arg(pin) );
    if( gSim->mPins[pin].isInput() )
    {
        ASSERT(isRead, QString("Pin %1 is INPUT and attempt to READ from it!").arg(pin));
    }
    else
    {
        ASSERT(!isRead, QString("Pin %1 is OUTPUT and attempt to WRITE in it!").arg(pin));
    }
#endif
}

#define SIM_CHECK_PIN_RANGE(__pin__) Q_ASSERT( __pin__ < SIM_PINS_COUNT)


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
    if( !gSim)
        return 0;

    return gSim->micros();
}

ulong millis()
{
    if( !gSim)
        return 0;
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
    if( !mSerialPort.isOpen() )
        return;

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

////////////////////////////////////////////////////////////////////////////////
/// Ethernet emulator Controllino Mega 2560
////////////////////////////////////////////////////////////////////////////////
#include <QTcpServer>
#include <QTcpSocket>

EthernetClass Ethernet;

String IPAddress::toString()
{
    return String(mAddr[0], DEC) + '.' + String(mAddr[1], DEC) + '.' + String(mAddr[2], DEC)  + '.' +  String(mAddr[3], DEC);
}

void EthernetClass::begin(uint8_t *mac, const IPAddress &ip, const IPAddress &dns, const IPAddress &gw, const IPAddress &mask)
{
    mIP = ip;

}

void EthernetClient::clear()
{
//    if( mSocket)
//    {
//        mSocket->disconnectFromHost();
//        mSocket->deleteLater();
//        mSocket = nullptr;
//    }
}

EthernetClient::~EthernetClient()
{
    clear();
}

bool EthernetClient::connect(IPAddress ip, uint16_t port)
{
    clear();

    QHostAddress addr(ip.toString().toQString());
    mSocket->connectToHost(addr, port);

    qDebug() << "EthernetClient connecting to" << addr.toString() << "@" << port << "...";

    bool result = mSocket->waitForConnected(5000);

    if( result )
        qDebug() << "EthernetClient connected!";
    else
        qDebug() << "EthernetClient connection timeout!";

    return result;
}

uint8_t EthernetClient::read()
{
    uint8_t b = 0;
    mSocket->read((char*)&b, 1);
    return b;
}

void EthernetClient::write(char *data, int count)
{
    if( !mSocket || !mSocket->isOpen())
    {
        qDebug() << "Error EthernetClient: Not connected and trying to send data!";
        return;
    }

    mSocket->write(data, count);
}

bool EthernetClient::available()
{
    if( !mSocket || !mSocket->isOpen())
        return false;

    return mSocket->bytesAvailable() > 0;
}

EthernetClient::operator bool()
{
    return mSocket && mSocket->isOpen();
}

EthernetClient EthernetServer::available()
{
    return mClient;
}

void EthernetServer::begin()
{
    mServer = new QTcpServer;
    QHostAddress addr(Ethernet.mIP.toString().toQString());

    connect(mServer, SIGNAL(newConnection()), this, SLOT(onConnection()));

    if( !mServer->listen(addr, mPort))
        qDebug() << "Simulator Server begin error listen!";
    else
        qDebug() << "Simulator listening on " << addr.toString() << "@" << mPort << "...";
}

void EthernetServer::onConnection()
{
    qDebug() << "Server client connected!";
    mClient = EthernetClient(mServer->nextPendingConnection());
}

EthernetServer::~EthernetServer()
{
    if( mServer)
        mServer->deleteLater();
    mServer = nullptr;
}
#endif // SIMULATOR














