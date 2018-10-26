#include "etherport.h"
#include "logger.h"

EtherPort::EtherPort() :
    mServer(ETH_PORT)
{

}

bool EtherPort::setup(bool isServer, uint8_t* _ip)
{
    mIsServer = isServer;

    uint8_t* ip =  _ip ? _ip :
#ifdef __PC__
    PLCL_IP;
#else
    PLC_IP;
#endif

    Ethernet.begin( PLC_MAC, ip, ETH_DNS, ETH_GW, ETH_MASK );

    bool result = true;
    if( isServer )
        mServer.begin();
    else
        result = mClient.connect(CP_IP, ETH_PORT);

    // show log
    printInfo();

    return result;
}

bool EtherPort::hasClient()
{
    if( mServer.available() )
    {
        if( !mClient)
            gLog.info("Client connected!");
        mClient = mServer.available();
    }

    return mClient;
}

void EtherPort::sendBuffer()
{
    mClient.write((char*)buffer(), CMD_SIZE);
}

void EtherPort::printInfo()
{
    IPAddress ipA = Ethernet.localIP();
    String ipStr = String(ipA[0]) + "." + String(ipA[1]) + "." + String(ipA[2]) + "." + String(ipA[3]);
    gLog.info( (isServer() ?  String(F("Server listening on:")) : String(F("Client connecting to:")))
               + ipStr + "@" + ETH_PORT );
}

bool EtherPort::isConnected()
{
    return isServer() ? hasClient() : client().available();
}


