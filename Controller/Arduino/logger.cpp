#include "logger.h"
#include "etherport.h"

Logger gLog;

void Logger::setEther(EtherPort *ether)
{
    mEther = ether;
}

void Logger::error(const String &str)
{
    String msg = String(F("E:")) + str;
    Serial.println(msg);
    delay(LOGGER_DELAY);

    if( mEther)
        mEther->sendLog(msg);
}

void Logger::warning(const String &str)
{
    String msg = String(F("W:")) + str;
    Serial.println(msg);
    delay(LOGGER_DELAY);

    if( mEther)
        mEther->sendLog(msg);
}

void Logger::sendBuffer()
{

}


