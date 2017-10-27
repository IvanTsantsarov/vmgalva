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
			simulateStart();
			mSerial->sendFloat(Cmd::CraneH, mCrane->h());
			mSerial->sendFloat(Cmd::CraneV, mCrane->v());
			mSerial->sendHello(); // send back hello
		}
		break;
		case CraneGotoH:
			mCrane->gotoH(mSerial->toFloat());
		break;
		case CraneGotoV:
			mCrane->gotoV(mSerial->toFloat());
		break;
		case CraneMoveH:
			mCrane->moveH((char)mSerial->toInt());
		break;
		case CraneMoveV:
			mCrane->moveV((char)mSerial->toInt());
		break;

		default:
			mSerial->sendError(UnknownCommand);
			break;
	}

	mTimeAlive = millis() + ALIVE_TIMEOUT;
}


void Controller::update()
{
	if( mSerial->update() )
		commandReady();

	mCrane->update(mSerial);


	if( millis() > mTimeAlive )
		mIsHello = false;

	if( mIsHello && (millis() > mTimeSendInfo) )
	{
		if( mCrane->isMovingH() )
			mSerial->sendFloat(Cmd::CraneH, mCrane->h());

		if( mCrane->isMovingV() )
			mSerial->sendFloat(Cmd::CraneV, mCrane->v());

		mTimeSendInfo = millis() + SEND_INFO_TIMEOUT;
	}

	simulate();
}

void Controller::simulateStart()
{
	// send all pools started
	for( int i = 0; i < 26; i++)
		mSerial->sendInt(PoolStart, (int)i);
}


void Controller::simulate()
{
	mCrane->simulate();
}
