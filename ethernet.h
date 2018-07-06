#ifndef SOCKET_H
#define SOCKET_H

#include <QTcpSocket>
#include <QObject>
#include "Controller/Arduino/com.h"

class Ethernet : public QObject, public Com
{
	Q_OBJECT

	bool mIsOK = false;
	QTcpSocket* mSocket = nullptr;

	bool mIsQuit = false;
public:
	Ethernet();
	void setup();
	bool connectToController();

	bool isOK(){ return mIsOK; }
	virtual ~Ethernet();
	void close();

	int available();
	char recieveChar();
	void sendBuffer();
	void flush();
};

#endif // EthernetPORT_H
