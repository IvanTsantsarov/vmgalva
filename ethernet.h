#ifndef ETHERNETPORT_H
#define ETHERNETPORT_H

#include <QTcpSocket>
#include <QObject>
#include "Controller/Arduino/plcpc.h"

class EthernetPort : public QObject, public PlcPc
{
	Q_OBJECT

    bool mIsConnected = false;
	QTcpSocket* mSocket = nullptr;

	bool mIsQuit = false;
    unsigned long mSilenceTime = 0;
    bool mIsLocal = true;
    QString mAddr;
    void resetSilenceTime();
public:
	EthernetPort();
	void setup();
    bool connectToController(bool isConnectLocal = false);

    bool isConnected(){ return mIsConnected; }
	virtual ~EthernetPort();
	void close();

	int available();
	char recieveChar();
	void sendBuffer();
	void flush();
    bool isLocal(){ return mIsLocal; }

    QString addr(){ return mAddr;}
    static QString networkName();
    static QString networkType();
};

#endif // ETHERNETPORT_H
