#include "crane.h"
#include "laserh.h"
#include "laserv.h"
#include "logger.h"

bool Crane::Dim::stop()
{
	if( !isMoving() )
		return false;

	mDP = mP;
	mDir = 0;
	return true;
}

Crane::Crane(char index, float h, float v) :
	mIndex(index), mH(h), mV(v)
{
	mLaserV = new LaserV;
	mLaserH = new LaserH(1);
}

void Crane::setup()
{
	mLaserH->setup();
}

void Crane::stop(EtherPort* ether)
{
	if( mH.stop() && !mH.isManual() )
		ether->sendCmd(Cmd::CraneArrivedH, mIndex);

	if( mV.stop() && !mV.isManual() )
		ether->sendCmd(Cmd::CraneArrivedV, mIndex);
}

void Crane::update(EtherPort* ether)
{
	if( mH.update() )
		ether->sendCmd(Cmd::CraneArrivedH, mIndex);

	if( mV.update() )
		ether->sendCmd(Cmd::CraneArrivedV, mIndex);

	if( !mLaserH->update() )
	{
		if( !mLaserH->isOk())
			gLog.error( String("Crane ") + mIndex + " Horiz laser:" + errString(mLaserH->error()) + ":" + mLaserH->errorStringSub() );
	}


	if( !mLaserV->update() )
	{
//		if( !mLaserV->isOk())
//			gLog.error( String("Crane ") + mIndex + " Vertical laser:" + mLaserV->errorString() );
	}
}

