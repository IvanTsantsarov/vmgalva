#include "etherport.h"
#include "logger.h"

bool EtherPort::setup(bool isServer)
{
	mIsServer = isServer;

    uint8_t* ip =
#ifdef   __PC__
    CONL_IP
#else
    CON_IP
#endif
;
    gLog.info( String(isServer ? "Server listening on:" : "Client connecting to:") + ip[0] + "." + ip[1] + "." + ip[2] + "." + ip[3] + "@" + ETH_PORT );
    Ethernet.begin( CON_MAC, ip, ETH_DNS, ETH_GW, ETH_MASK );

    if( isServer )
        mServer.begin();
    else
        return mClient.connect(SRV_IP, ETH_PORT);

	return true;
}

