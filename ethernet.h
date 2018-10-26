#ifndef ETHERNETPORT_H
#define ETHERNETPORT_H

#include <QTcpSocket>
#include <QObject>
#include "Controller/Arduino/plcpc.h"

class EthernetPort : public QObject, public PlcPc
{
	Q_OBJECT

	bool mIsOK = false;
	QTcpSocket* mSocket = nullptr;

	bool mIsQuit = false;
    unsigned long mSilenceTime = 0;
    bool mIsLocal = true;
public:
	EthernetPort();
	void setup();
    bool connectToController(bool isConnectLocal = false);

	bool isOK(){ return mIsOK; }
	virtual ~EthernetPort();
	void close();

	int available();
	char recieveChar();
	void sendBuffer();
	void flush();
    bool isLocal(){ return mIsLocal; }
};

#endif // ETHERNETPORT_H
