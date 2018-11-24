#include "logger.h"
#include "etherport.h"

Logger gLog;

String Logger::makeColor(Logger::Color fg, Logger::Color bk)
{
    return String(F("\033[")) + String((int)fg, DEC) + F(";") + String((int)bk, DEC) + F("m");
}

void Logger::setEther(EtherPort *ether)
{
    mEther = ether;
}

void Logger::setCurrentColor(Logger::Color fg, Logger::Color bk)
{
    if( mIsColor )
        print( makeColor(fg, bk) );
    else
        println("Error: Colors not enabled!");
}

void Logger::printColor(const String &str, bool isSend, Logger::Color fg, Logger::Color bk)
{
    String msg = mIsColor ? makeColor(fg, bk) + str : str;

    Serial.println(msg);
    delay(LOGGER_DELAY);

    if( isSend && mEther )
        mEther->sendLog(msg);

    if( mIsColor )
        print( makeColor() );
}

void Logger::info(const String &str)
{
    printColor( String(F("I:")) + str, false, Color::FG_GREEN );
}

void Logger::error(const String &str)
{
    printColor( String(F("I:")) + str, true, Color::FG_RED );
}

void Logger::warning(const String &str)
{
    printColor( String(F("W:")) + str, true, Color::FG_YELLOW );
}

void Logger::sendBuffer()
{

}


