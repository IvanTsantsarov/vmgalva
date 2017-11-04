#include "controller.h"
#include "includes.h"
#include "defines.h"
#include "commands.h"
#include "serialport.h"
#include "crane.h"


Controller::Controller()
{
	mCrane = new Crane;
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

	// Do not accept commands until handshake
	if( !mIsHello && !mSerial->isHello() )
	{
		// Serial.println("No access!");
		return;
	}

	switch(cmd)
	{
		case Hello:
		{
			mIsHello = true;
			mSerial->sendHello(); // send back hello

			mSerial->sendFloat(Cmd::CraneH, mCrane->h());
			mSerial->sendFloat(Cmd::CraneV, mCrane->v());
			mSerial->flush();
		}
		break;
		case CraneGotoH: mCrane->gotoH(mSerial->toFloat()); break;
		case CraneGotoV: mCrane->gotoV(mSerial->toFloat()); break;
		case CraneMoveH: mCrane->moveH(mSerial->toInt()); break;
		case CraneMoveV: mCrane->moveV(mSerial->toInt()); break;

		case CraneMinH: mCrane->setMinH(mSerial->toFloat()); break;
		case CraneMaxH: mCrane->setMaxH(mSerial->toFloat()); break;
		case CraneMinV: mCrane->setMinV(mSerial->toFloat()); break;
		case CraneMaxV: mCrane->setMaxV(mSerial->toFloat()); break;
		case CraneStop: mCrane->stop(mSerial); break;

		case Simulation: simEnable((bool)mSerial->toInt()); break;
		case SimulationSpeed: simSetSpeed(mSerial->toFloat()); break;

		default:
			mSerial->sendError(UnknownCommand);
			break;
	}
}


void Controller::update()
{
	if( mSerial->update() )
		commandReady();

	mCrane->update(mSerial);

	if( mIsHello && (millis() > mTimeSendInfo) )
	{
		if( mCrane->isMovingH() )
			mSerial->sendFloat(Cmd::CraneH, mCrane->h());

		if( mCrane->isMovingV() )
			mSerial->sendFloat(Cmd::CraneV, mCrane->v());

		if( mCrane->isMovingH() || mCrane->isMovingV() )
			mSerial->flush();

		mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;
	}

	if( mIsSim)
		simProcess();
}

void Controller::simStart()
{
	// send all pools started
	for( int i = 0; i < 26; i++)
		mSerial->sendInt(PoolStart, (int)i);
}


void Controller::simProcess()
{
	mCrane->simulate(mSimSpeed);
}
