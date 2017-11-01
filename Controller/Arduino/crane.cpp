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

void Crane::stop(SerialPort* serial)
{
	if( mH.stop() && !mH.isManual() )
		serial->sendCmd(Cmd::CraneArrivedH);

	if( mV.stop() && !mV.isManual() )
		serial->sendCmd(Cmd::CraneArrivedV);
}

void Crane::update(SerialPort* serial)
{
	if( mH.update() )
		serial->sendCmd(Cmd::CraneArrivedH);

	if( mV.update() )
		serial->sendCmd(Cmd::CraneArrivedV);
}

