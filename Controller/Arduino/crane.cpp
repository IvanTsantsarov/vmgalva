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

void Crane::stop(SerialPort* serial, unsigned char index)
{
	if( mH.stop() && !mH.isManual() )
		serial->sendCmd(Cmd::CraneArrivedH, index);

	if( mV.stop() && !mV.isManual() )
		serial->sendCmd(Cmd::CraneArrivedV, index);
}

void Crane::update(SerialPort* serial, unsigned char index)
{
	if( mH.update() )
		serial->sendCmd(Cmd::CraneArrivedH, index);

	if( mV.update() )
		serial->sendCmd(Cmd::CraneArrivedV, index);
}

