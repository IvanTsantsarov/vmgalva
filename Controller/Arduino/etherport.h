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
	EtherPort() : mServer(ETH_PORT){}

	bool setup(bool isServer);

	bool hasClient()
	{
		if( mServer.available() && !mClient )
			mClient = mServer.available();

		return mClient;
	}
	EthernetClient client(){ return mClient; }

	bool connect(IPAddress ip) { return mClient.connect( ip, ETH_PORT); }
	int available()	{ return mClient.available(); }
	char recieveChar()	{ return mClient.read();	}
	void sendBuffer() { mClient.write((char*)buffer(), CMD_SIZE);	}
	void flush(){ mClient.flush(); }
	bool connected(){ return mClient.connected(); }

	bool isServer(){ return mIsServer; }
};


#endif // SERIALPORT_H
