#include "crane.h"
#include "serialport.h"

bool Crane::Dim::stop()
{
	if( !isMoving() )
		return false;

	mDP = mP;
	mDir = 0;
	return true;
}

Crane::Crane(float h, float v) :
	mH(h), mV(v)
{

}

void Crane::stop(EtherPort* ether, unsigned char index)
{
	if( mH.stop() && !mH.isManual() )
		ether->sendCmd(Cmd::CraneArrivedH, index);

	if( mV.stop() && !mV.isManual() )
		ether->sendCmd(Cmd::CraneArrivedV, index);
}

void Crane::update(EtherPort* ether, unsigned char index)
{
	if( mH.update() )
		ether->sendCmd(Cmd::CraneArrivedH, index);

	if( mV.update() )
		ether->sendCmd(Cmd::CraneArrivedV, index);
}

