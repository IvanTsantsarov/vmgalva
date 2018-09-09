// #include <malloc.h>

#include "controller.h"
#include "includes.h"
#include "defines.h"
#include "commands.h"
#include "errors.h"
#include "logger.h"
#include "etherport.h"
#include "crane.h"

extern "C" char *sbrk(int i); // black magic

Controller::Controller()
{
	mEther = new EtherPort;

    for(  char i = 0; i < CRANES_COUNT; i ++)
	{
        mCrane[i] = new Crane(mEther, i, i ? SIM_CRANE2_X : SIM_CRANE1_X, 0);
	}
}

void Controller::setup()
{
    gLog.begin();
	gLog.info("==========================");
    gLog.info(String(NAME) + " " + String(VERSION_MAJOR) + "." + String(VERSION_MINOR));
	gLog.info("==========================");

	mEther->setup(true);

	mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;

	for( int i = 0; i < CRANES_COUNT; i ++)
		mCrane[i]->setup();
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

		case Cmd::Version:
			mEther->sendVersion(VERSION_MAJOR, VERSION_MINOR);
		break;

		case Cmd::MemFree:
			mEther->sendInt( Cmd::MemFree, memFree() );
		break;

		case Cmd::CraneGotoH: mCrane[index]->gotoH(mEther->toFloat()); break;
		case Cmd::CraneGotoV: mCrane[index]->gotoV(mEther->toFloat()); break;
		case Cmd::CraneMoveH: mCrane[index]->moveH(mEther->toInt()); break;
		case Cmd::CraneMoveV: mCrane[index]->moveV(mEther->toInt()); break;

		case Cmd::CraneMinH: mCrane[index]->setMinH(mEther->toFloat()); break;
		case Cmd::CraneMaxH: mCrane[index]->setMaxH(mEther->toFloat()); break;
		case Cmd::CraneMinV: mCrane[index]->setMinV(mEther->toFloat()); break;
		case Cmd::CraneMaxV: mCrane[index]->setMaxV(mEther->toFloat()); break;
        case Cmd::CraneProxPin: mCrane[index]->setProximityPin((uint8_t)mEther->toInt()); break;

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


	if( gLog.available() )
	{
		String serialCmd;
		while(gLog.available())
			serialCmd += gLog.recieveChar();

		gLog.info( String("Received:") + serialCmd );
		gLog.error("Sorry, commands not available currently!");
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

