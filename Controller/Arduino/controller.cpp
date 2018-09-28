// #include <malloc.h>

#include "controller.h"
#include "includes.h"
#include "defines.h"
#include "commands.h"
#include "errors.h"
#include "logger.h"
#include "etherport.h"
#include "crane.h"
#include "laser.h"

extern "C" char *sbrk(int i); // black magic

Controller::Controller()
{
	mEther = new EtherPort;

    mCrane[0] = new Crane(mEther, 0, SIM_CRANE1_X, 0);

/*
 *  // Uncomment if there is a second crane
    if( CRANES_COUNT > 1)
    {

        mCrane[1] = new Crane(mEther, 0,
                              CRANE2_PIN_LEFT, CRANE2_PIN_RIGHT, CRANE2_PIN_HFAST,
                              CRANE2_PIN_UP, CRANE2_PIN_DOWN, CRANE2_PIN_VFAST,
                              SIM_CRANE2_X, 0);
  }
  */

}

void Controller::setup()
{
    gLog.begin();
	gLog.info("==========================");
    gLog.info(String(NAME) + " " + String(VERSION_MAJOR) + "." + String(VERSION_MINOR));
	gLog.info("==========================");

	mEther->setup(true);

	mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;

    mCrane[0]->setup( CRANE1_PIN_LEFT, CRANE1_PIN_RIGHT,
                      CRANE1_PIN_UP, CRANE1_PIN_DOWN,
                      CRANE1_PIN_SLOW );
}

void Controller::commandReady()
{
	unsigned char index = mEther->index();

	// Do not accept commands until handshake
	if( !mIsHello && !mEther->isHello() )
	{
		mEther->sendError(Err::WrongHello);
		return;
	}

	// gLog.info( String("Cmd=") + (int)mEther->cmd());
	switch(mEther->cmd())
	{
		case Cmd::Hello:
		{
			mEther->client().flush();

			mIsHello = true;
			mEther->sendHello(); // send back hello
			gLog.info("Hello command!");

			for( unsigned char i = 0; i < CRANES_COUNT; i ++)
			{
				mEther->sendFloat(Cmd::CraneH, mCrane[i]->h(), i);
				mEther->sendFloat(Cmd::CraneV, mCrane[i]->v(), i);
			}

			mEther->flush();
		}
		break;

        case Cmd::CraneRelays:
            mCrane[index]->setup( mEther->toByte(2), mEther->toByte(3), mEther->toByte(4), mEther->toByte(5), mEther->toByte(6) );
        break;

		case Cmd::Version:
			mEther->sendVersion(VERSION_MAJOR, VERSION_MINOR);
		break;

		case Cmd::MemFree:
			mEther->sendInt( Cmd::MemFree, memFree() );
		break;

        case Cmd::LaserGet:
            if( mCrane[index]->laserH()->measure() )
                mEther->sendFloat(Cmd::LaserGet, mCrane[index]->laserH()->distance(), index );
        break;

		case Cmd::CraneGotoH: mCrane[index]->gotoH(mEther->toFloat()); break;
		case Cmd::CraneGotoV: mCrane[index]->gotoV(mEther->toFloat()); break;
		case Cmd::CraneMoveH: mCrane[index]->moveH(mEther->toInt()); break;
		case Cmd::CraneMoveV: mCrane[index]->moveV(mEther->toInt()); break;

		case Cmd::CraneMinH: mCrane[index]->setMinH(mEther->toFloat()); break;
		case Cmd::CraneMaxH: mCrane[index]->setMaxH(mEther->toFloat()); break;
		case Cmd::CraneMinV: mCrane[index]->setMinV(mEther->toFloat()); break;
		case Cmd::CraneMaxV: mCrane[index]->setMaxV(mEther->toFloat()); break;
        // case Cmd::CraneProxPin: mCrane[index]->setProximityPin((uint8_t)mEther->toInt()); break;

        case Cmd::CraneStop: mCrane[index]->stop(); break;

		case Cmd::Simulation: simEnable((bool)mEther->toInt()); break;
		case Cmd::SimulationSpeed: simSetSpeed(mEther->toFloat()); break;

		default:
			mEther->sendError(Err::UnknownCommand);
			break;
    }
}

void Controller::update()
{
    // update ethernet first
    if( mEther->isServer() ? mEther->hasClient() : mEther->client().available() )
	{
		if( mEther->update() )
			commandReady();
	}

    // update cranes
    for( unsigned char i = 0; i < CRANES_COUNT; i ++)
    {
        mCrane[i]->update(mIsSim, mSimSpeed);
    }

    processUSB();

	if( !mIsHello )
		return;

	if( millis() > mTimeSendInfo )
	{
		for( unsigned char i = 0; i < CRANES_COUNT; i ++)
		{
            // send always position of the crane

            //if( mCrane[i]->isMovingH() )
                mEther->sendFloat(Cmd::CraneH, mCrane[i]->h(), i); // send mm

            //if( mCrane[i]->isMovingV() )
                mEther->sendFloat(Cmd::CraneV, mCrane[i]->v(), i); // send mm

            //if( mCrane[i]->isMovingH() || mCrane[i]->isMovingV() )
				mEther->flush();
		}

		mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;
	}

}

void Controller::simEnable(bool is)
{
    mIsSim = is;
}

int Controller::memFree()
{
    /*
 *   This is mem free for arduino due
	register char * stack_ptr asm ("sp"); // stack pointer register
	struct mallinfo mi = mallinfo();
 
	char *heapend=sbrk(0);
	return stack_ptr - heapend + mi.fordblks;
*/
#ifndef __PC__
  extern int __heap_start, *__brkval;
  int v;
  return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval);
#else
	return 8000000;
#endif
}




void Controller::simStart()
{
	// send all pools started
	for( unsigned int i = 0; i < 26; i++)
		mEther->sendInt(Cmd::Pool, (int)PoolStatus::Start, i);
}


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

    if( cmd.equals(F("help")) )
    {
        gLog.println(F("=== COMMANDS ==="));
        gLog.println(F("laser <on/off/get>: Start/Stop laser and get distance in mm"));
        gLog.println(F("mem: Get free memory"));
        gLog.println(F("======"));
    }else
    if( cmd.equals(F("laser")) )
    {
        if( mCrane[0]->laserH() )
        {
            if( arg.equals("on"))
            {
                gLog.println(F("Starting laser..."));
                mCrane[0]->laserH()->start();
            }else
            if( arg.equals("off"))
            {
                gLog.println(F("Stoping laser..."));
                mCrane[0]->laserH()->stop();
            }else
            if( arg.equals("get"))
            {
                gLog.println(F("Laser measuring..."));
                if( !mCrane[0]->laserH()->measure() )
                {
                    gLog.error( String(F("Laser measurment failed!")) + String(errString(mCrane[0]->laserH()->error(), false)) );
                    gLog.error( String((int)mCrane[0]->laserH()->error(), DEC) );
                }
                else
                    gLog.println( String(F("Laser dist:")) + String(mCrane[0]->laserH()->distance()) + String(F(" mm")) );
            }else
                gLog.error(String(F("Invalid argument:")) + arg);

        }else
            gLog.error(F("Crane not available"));

    }else
    if( cmd.equals(F("mem")) )
    {
        gLog.println(String(F("Free mem:")) + String(memFree(), DEC));
    }else
        gLog.println(String(F("Unknown command:")) + cmd);
}
