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
    gLog.printColor( String(">") + serialStr, false, Logger::Color::FG_CYAN );

    String cmd;
    int len = serialStr.length();

    // Empty line
    if( !len) {
        return;
    }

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

    if( cmd.equals(F("help")) )
    {
        gLog.setCurrentColor(Logger::Color::FG_YELLOW_BR);
        gLog.println(F("=== COMMANDS =================================================="));
        gLog.println(F("color <on/off>______On/off color output"));
        gLog.println(F("crane <num>_________Set current crane"));
        gLog.println(F("dbg <on/off>________On/off debug output"));
        gLog.println(F("exit________________Quit program for PC, or handgs on PLC"));
        gLog.println(F("ip <new IP>_________Set IP4. If argument is missing - returns IP4"));
        gLog.println(F("laser <on/off/get>__Laser start/stop and get distance in mm"));
        gLog.println(F("laser <pon/poff>____Laser pointer on/off"));
        gLog.println(F("laser <out>_________Laser on/off output"));
        gLog.println(F("mac_________________Print MAC address"));
        gLog.println(F("mem_________________Get free memory"));
        gLog.println(F("p___________________toggle pause"));
        gLog.println(F("r[0..15] <on/off>___Relay on/off"));
        gLog.println(F("rst_________________Reset"));
        gLog.println(F("seth <pos>__________Set crane horizontal position"));
        gLog.println(F("sw[0..2]____________Returns t-switch status"));
        gLog.println(F("================================================================="));
        gLog.setCurrentColor();
        return;
    }else
    if( cmd.equals(F("exit")))
    {
#ifndef __PC__
        gLog.println(F("Restarting..."));
        restart();
#endif
        mIsExit = true;
        return;
    }


    String arg = serialStr.substring(i, len);
    arg.trim();
    const int argLen = arg.length();

    int relay = -1;
    int sw = -1;

    if( !mCranesCount ) {
        gLog.error(F("No cranes!"));
        return;
    }

    Crane* crane = mCranes[mCurrentCrane];
    bool mIsArgInvalid = false;


    if( cmd.equals(F("color")) )
    {
        if( !arg.length() )
        {
            gLog.println( gLog.isColor() ? F("Color is ON") : F("Color is OFF") );
        }else
        if( arg.equals(F("on")))
        {
            gLog.setColor(true);
        }else
        if( arg.equals(F("off")))
        {
            gLog.setColor(false);
        }else
            mIsArgInvalid = true;
    }else
    if(cmd.equals(F("crane"))) {
        mCurrentCrane = arg.toInt();
        if( mCurrentCrane < 0) mCurrentCrane = 0;
        else
        if( mCurrentCrane >= mCranesCount ) mCurrentCrane = mCranesCount - 1;
        gLog.println( String(F("Current crane set to:")) + mCurrentCrane);
    }else
    if( cmd.equals(F("dbg")) )
    {
        if( arg.equals(F("on")))
        {
            gLog.setDebug(true);
        }else
        if( arg.equals(F("off")))
        {
            gLog.setDebug(false);
        }else
            mIsArgInvalid = true;
    }else
    if( cmd.equals(F("ip")) )
    {
        if( !arg.length() )
        {
            mEther->printInfo();
            return;
        }

        uint8_t ip[4] = {0};
        // this bew body is for avoid fragmentation
        // and to destroy "String ipStr[4];"
        {
            int ipIndex = 0;
            String ipStr[4];
            for( int i = 0; i < argLen; i ++ )
            {
                const char ch = arg[static_cast<uint8_t>(i)];
                if( '.' == ch )
                {
                    ipIndex ++;
                    if( ipIndex > 3)
                        break;
                }else
                if( '0' < ch || '9' > ch)
                {
                    gLog.error(F("ip4 address must contain only numbers!"));
                    return;
                }else
                    ipStr[ipIndex] += ch;
            }

            if( ipIndex != 3 )
            {
                gLog.error(F("Invalid ip4 address"));
                return;
            }

            for( int i = 0; i < 4; i ++ )
            {
                int l = ipStr[i].length();
                if( !l && l > 3 )
                {
                    gLog.error(SF(Invalid ip4 address cell ) + SD(i));
                    return;
                }
                ip[i] = static_cast<uint8_t>(ipStr[i].toInt());
            }
        }

        mEther->setup(IS_SERVER, ip);

    }else
    if( cmd.equals(F("laser")) )
    {
        if( crane->H().laser() )
        {            
            if( !arg.length() )
            {
                gLog.println( crane->H().laser()->getName());
                gLog.println( String(F("Laser is ")) +
                              (crane->H().laser()->isRuning() ?
                               String(F("ON")) : String(F("OFF")) ) );
            }else
            if( arg.equals("on"))
            {
                gLog.println(F("Starting laser..."));
                crane->H().laser()->start();
            }else
            if( arg.equals("off"))
            {
                gLog.println(F("Stoping laser..."));
                crane->H().laser()->stop();
            }else
            if( arg.equals("get"))
            {
                gLog.println(F("Laser measuring..."));
                if( !crane->H().laser()->measure() )
                {
                    gLog.error( String(F("Laser measurment failed!")) + String(errString(crane->H().laser()->error())) );
                    gLog.error( String((int)crane->H().laser()->error(), DEC) );
                }else {
                    gLog.info(String(F("dist=")) + crane->H().laser()->distance());
                }
            }else
            if( arg.equals("pon")){
                gLog.println(F("Laser pointer on..."));
                crane->H().laser()->pointerOn(true);
            }else
            if( arg.equals("poff")){
                gLog.println(F("Laser pointer off..."));
                crane->H().laser()->pointerOn(false);
            }else
            if( arg.equals("out")){
                mIsLaserOutput = !mIsLaserOutput;
                gLog.println( String(F("Laser output ")) + (mIsLaserOutput? F("ON") : F("OFF")) );
                crane->H().laser()->showInLogger(mIsLaserOutput);
            }
            else
                mIsArgInvalid = true;

        }else
            gLog.error(F("Crane laser not available"));

    }else
    if( cmd.equals(F("mac")) )
    {
        gLog.println(mEther->mac());
    }
    else
    if( cmd.equals(F("mem")) )
    {
        gLog.println(String(F("Free mem:")) + String(memFree(), DEC));
    }
    else if( cmd.equals(F("p")) )
    {
        pause(!isPaused());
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
    else if( cmd.equals(F("seth")) ) {
        crane->H().set(arg.toFloat(), false);
    }
    else if( cmd.equals(F("sw0")) ) sw = 0;
    else if( cmd.equals(F("sw1")) ) sw = 1;
    else if( cmd.equals(F("sw2")) ) sw = 2;
    else
        gLog.error(String(F("Unknown command:")) + cmd);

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

    if( mIsArgInvalid )
    {
        gLog.error(String(F("Invalid argument:")) + arg);
    }
}


