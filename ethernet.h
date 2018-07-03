#ifndef SOCKET_H
#define SOCKET_H

#include <QTcpSocket>
#include <QThread>
#include "Controller/Arduino/com.h"

class Ethernet : public Com, public QThread
{
	bool mIsOK = false;
	QTcpSocket* mSocket = nullptr;

	bool connectToController();
	bool mIsQuit = false;
public:
	Ethernet();
	void run() Q_DECL_OVERRIDE;

	bool isOK(){ return mIsOK; }
	virtual ~Ethernet();
	void close();

	int available();
	char recieveChar();
	void sendBuffer();
	void flush();
};

#endif // EthernetPORT_H
