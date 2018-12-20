#ifndef ETHERPORT_H
#define ETHERPORT_H

#include "plcpc.h"
#include "includes.h"
#include "defines.h"

class EtherPort : public PlcPc
{
	EthernetClient mClient;
	EthernetServer mServer;
	bool mIsServer = false;
public:
    EtherPort();

    bool setup(bool isServer, uint8_t *_ip = nullptr);

    bool hasClient();
	EthernetClient client(){ return mClient; }

	bool connect(IPAddress ip) { return mClient.connect( ip, ETH_PORT); }
    void disconnect();
	int available()	{ return mClient.available(); }
	char recieveChar()	{ return mClient.read();	}
    void sendBuffer();
	void flush(){ mClient.flush(); }
	bool connected(){ return mClient.connected(); }
    void printInfo();

	bool isServer(){ return mIsServer; }

    bool isConnected();

    // send null terminated log from PLC to PC
    void sendLog(const String& str, uint8_t index = 0);

    String mac(); // returns MAC

};


#endif // SERIALPORT_H


