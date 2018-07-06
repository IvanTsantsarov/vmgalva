#include "etherport.h"

bool EtherPort::setup(bool isServer)
{
	mIsServer = isServer;

	Ethernet.begin( CON_MAC, CON_IP, ETH_DNS, ETH_GW, ETH_MASK );

	if( !isServer )
		return mClient.connect(SRV_IP, ETH_PORT);


	mServer.begin();
	return true;
}

