#include "logger.h"
#include "controller.h"
#include "laser.h"
#include "relay.h"
#include "tswitch.h"
#include "crane.h"

void Controller::processUSB()
{
    if( !gLog.available() )
        return;

    String serialStr;
    while(gLog.available())
        serialStr += gLog.recieveChar();

    serialStr.trim();
    gLog.println( String(">") + serialStr );

    String cmd;
    int len = serialStr.length();
    int i;
    for( i = 0; i < len; i ++ )
    {
        char ch = serialStr[i];
        if( !isalnum(ch))
            break;
        // make it lowercase
        if( ch >= 'A' && ch <= 'Z' )
            ch += 'a' - 'A';
        cmd += ch;
    }

    String arg = serialStr.substring(i, len);
    arg.trim();

    int relay = -1;
    int sw = -1;

    if( cmd.equals(F("help")) )
    {
        gLog.println(F("=== COMMANDS ==="));
        gLog.println(F("ip <new IP>: Set IP. If argument is missing - returns IP"));
        gLog.println(F("laser <on/off/get>: Start/Stop laser and get distance in mm"));
        gLog.println(F("mem: Get free memory"));
        gLog.println(F("r[0..15] <on/off>: Relay on/off"));
        gLog.println(F("rst: Reset"));
        gLog.println(F("sw[0..2] : Returns t-switch status"));
        gLog.println(F("======"));
    }else
    if( cmd.equals(F("ip")) )
    {
        if( !arg.length() )
        {
            mEther->printInfo();
            return;
        }
    }else
    if( cmd.equals(F("laser")) )
    {
        if( mCrane[0]->H().laser() )
        {
            if( arg.equals("on"))
            {
                gLog.println(F("Starting laser..."));
                mCrane[0]->H().laser()->start();
            }else
            if( arg.equals("off"))
            {
                gLog.println(F("Stoping laser..."));
                mCrane[0]->H().laser()->stop();
            }else
            if( arg.equals("get"))
            {
                gLog.println(F("Laser measuring..."));
                if( !mCrane[0]->H().laser()->measure() )
                {
                    gLog.error( String(F("Laser measurment failed!")) + String(errString(mCrane[0]->H().laser()->error(), false)) );
                    gLog.error( String((int)mCrane[0]->H().laser()->error(), DEC) );
                }
            }else
                gLog.error(String(F("Invalid argument:")) + arg);

        }else
            gLog.error(F("Crane laser not available"));

    }else
    if( cmd.equals(F("mem")) )
    {
        gLog.println(String(F("Free mem:")) + String(memFree(), DEC));
    }
    else if( cmd.equals(F("r0")) ) relay = 0;
    else if( cmd.equals(F("r1")) ) relay = 1;
    else if( cmd.equals(F("r2")) ) relay = 2;
    else if( cmd.equals(F("r3")) ) relay = 3;
    else if( cmd.equals(F("r4")) ) relay = 4;
    else if( cmd.equals(F("r5")) ) relay = 5;
    else if( cmd.equals(F("r6")) ) relay = 6;
    else if( cmd.equals(F("r7")) ) relay = 7;
    else if( cmd.equals(F("r8")) ) relay = 8;
    else if( cmd.equals(F("r9")) ) relay = 9;
    else if( cmd.equals(F("r10")) ) relay = 10;
    else if( cmd.equals(F("r11")) ) relay = 11;
    else if( cmd.equals(F("r12")) ) relay = 12;
    else if( cmd.equals(F("r13")) ) relay = 13;
    else if( cmd.equals(F("r14")) ) relay = 14;
    else if( cmd.equals(F("r15")) ) relay = 15;

    else if( cmd.equals(F("rst")) ) restart();

    else if( cmd.equals(F("sw0")) ) sw = 0;
    else if( cmd.equals(F("sw1")) ) sw = 1;
    else if( cmd.equals(F("sw2")) ) sw = 2;
    else
        gLog.println(String(F("Unknown command:")) + cmd);

    // relay on/off
    if( 0 <= relay )
    {
        Relay r(relay);
        if( arg.equals("on") )
            r.on();
        else
        if( arg.equals("off") )
            r.off();
        else
            gLog.error(String(F("Invalid argument:")) + arg);
    }

    if( 0 <= sw)
    {
        // gLog.println( String(F("Tswitch ")) + String(sw, DEC) + F(" is ") + (tsw.isOn() ? F("ON") : F("OFF")) );
        gLog.println( F("Not implemented. See PLC leds"));
    }
}
