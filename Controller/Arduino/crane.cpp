#include "crane.h"
#include "serialport.h"

void Crane::update(SerialPort* serial)
{
	if( mH.update() )
		serial->sendCmd(Cmd::CraneArrivedH);

	if( mV.update() )
		serial->sendCmd(Cmd::CraneArrivedV);
}
