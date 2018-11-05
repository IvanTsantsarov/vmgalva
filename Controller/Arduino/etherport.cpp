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

void EtherPort::sendLog(const String &str, uint8_t index)
{
    int len = str.length();
    if( len >= UINT16_MAX )
        len = UINT16_MAX;
    sendShort(Cmd::Log, static_cast<uint16_t>(len), index);

    // WARNING!! MEMORY FRAGMENTATION HAZARD!
    char* buff = new char[len];
    str.getBytes(buff, len);
    mClient.write(buff, len);
    delete [] buff;
}

String EtherPort::mac()
{
    String str;
    for( int i = 0; i < 6; i ++)
    {
        if( i )
            str += SF(:);

        str += String(PLC_MAC[i],HEX);
    }

    return str;
}


void EtherPort::printInfo()
{
    IPAddress ipA = Ethernet.localIP();
    String ipStr = String(ipA[0]) + "." + String(ipA[1]) + "." + String(ipA[2]) + "." + String(ipA[3]);
    gLog.info( (isServer() ?  String(F("Server listening on:")) : String(F("Client connecting to:")))
               + ipStr + "@" + ETH_PORT + SPACE + SF(MAC:) + mac() );
}


bool EtherPort::isConnected()
{
    return isServer() ? hasClient() : client().available();
}



