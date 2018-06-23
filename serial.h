#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <QSerialPort>
#include <QThread>
#include "Controller/Arduino/com.h"

class Serial : public Com, public QThread
{
	bool mIsOK = false;
	QSerialPort* mSerialPort = nullptr;

	bool findCorrect();
	bool mIsQuit = false;
public:
	Serial();
	void run() Q_DECL_OVERRIDE;

	bool isOK(){ return mIsOK; }
	virtual ~Serial();
	void close();

	int available();
	char recieveChar();
	void sendBuffer();
	void flush();

};

#endif // SERIALPORT_H
