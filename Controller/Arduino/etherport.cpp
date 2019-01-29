#include "etherport.h"
#include "logger.h"

EtherPort::EtherPort() :
    mServer(ETH_PORT)
{

}

bool EtherPort::setup(bool isServer, uint8_t* _ip)
{
    mIsServer = isServer;

    uint8_t* ip =  _ip && _ip[0] ? _ip :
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
            gLog.info("* Connected!");
        mClient = mServer.available();
    }

    return mClient;
}

void EtherPort::disconnect()
{
    if( mClient.available() )
    {
        gLog.info("* Disconnected!");
        mClient.stop();
    }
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
    char m[18] = {0};
    int j = 0;
    for( int i = 0; i < 6; i ++)
    {
        if( i )
            m[j++] = ':';

        uint8_t d = PLC_MAC[i];
        char l = d & 0xF;
        char h = (d >> 4) & 0xF;

        if( l >= 0 && l<= 9) l += 48;
        else l += 55;

        if( h >= 0 && h <= 9) h += 48;
        else h += 55;

        m[j++] = h;
        m[j++] = l;
    }

    return String(m);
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



