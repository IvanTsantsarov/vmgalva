// #include <malloc.h>

#include "controller.h"
#include "includes.h"
#include "defines.h"
#include "commands.h"
#include "serialport.h"
#include "crane.h"

extern "C" char *sbrk(int i); // black magic

Controller::Controller()
{
	for( unsigned char i = 0; i < CRANES_COUNT; i ++)
	{
		mCrane[i] = new Crane(i ? SIM_CRANE2_X : SIM_CRANE1_X, 0);
	}

	mSerial = new SerialPort;
}

void Controller::setup()
{
	mSerial->setup();
	mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;
}

void Controller::commandReady()
{
	Cmd cmd = mSerial->cmd();
	unsigned char index = mSerial->index();

	// Do not accept commands until handshake
	if( !mIsHello && !mSerial->isHello() )
	{
		mSerial->sendError(Err::WrongHello);
		return;
	}

	switch(cmd)
	{
		case Cmd::Hello:
		{
			mIsHello = true;
			mSerial->sendHello(); // send back hello

			for( unsigned char i = 0; i < CRANES_COUNT; i ++)
			{
				mSerial->sendFloat(Cmd::CraneH, mCrane[i]->h(), i);
				mSerial->sendFloat(Cmd::CraneV, mCrane[i]->v(), i);
			}

			mSerial->flush();
		}
		break;

		case Cmd::Version:
			mSerial->sendVersion(VERSION_MAJOR, VERSION_MINOR);
		break;

		case Cmd::MemFree:
			mSerial->sendInt( Cmd::MemFree, memFree() );
		break;

		case Cmd::CraneGotoH: mCrane[index]->gotoH(mSerial->toFloat()); break;
		case Cmd::CraneGotoV: mCrane[index]->gotoV(mSerial->toFloat()); break;
		case Cmd::CraneMoveH: mCrane[index]->moveH(mSerial->toInt()); break;
		case Cmd::CraneMoveV: mCrane[index]->moveV(mSerial->toInt()); break;

		case Cmd::CraneMinH: mCrane[index]->setMinH(mSerial->toFloat()); break;
		case Cmd::CraneMaxH: mCrane[index]->setMaxH(mSerial->toFloat()); break;
		case Cmd::CraneMinV: mCrane[index]->setMinV(mSerial->toFloat()); break;
		case Cmd::CraneMaxV: mCrane[index]->setMaxV(mSerial->toFloat()); break;
		case Cmd::CraneStop: mCrane[index]->stop(mSerial, index); break;

		case Cmd::Simulation: simEnable((bool)mSerial->toInt()); break;
		case Cmd::SimulationSpeed: simSetSpeed(mSerial->toFloat()); break;

		default:
			mSerial->sendError(Err::UnknownCommand);
			break;
	}
}


void Controller::update()
{
	if( mSerial->update() )
		commandReady();

	for( unsigned char i = 0; i < CRANES_COUNT; i ++)
		mCrane[i]->update(mSerial, i);

	if( mIsHello && (millis() > mTimeSendInfo) )
	{
		for( unsigned char i = 0; i < CRANES_COUNT; i ++)
		{
			if( mCrane[i]->isMovingH() )
				mSerial->sendFloat(Cmd::CraneH, mCrane[i]->h(), i);

			if( mCrane[i]->isMovingV() )
				mSerial->sendFloat(Cmd::CraneV, mCrane[i]->v(), i);

			if( mCrane[i]->isMovingH() || mCrane[i]->isMovingV(), i )
				mSerial->flush();
		}

		mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;
	}

	if( mIsSim)
		simProcess();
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
#ifndef __linux__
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
		mSerial->sendInt(Cmd::Pool, (int)PoolStatus::Start, i);
}


void Controller::simProcess()
{
	for( unsigned char i = 0; i < CRANES_COUNT; i ++)
		mCrane[i]->simulate(mSimSpeed);
}
