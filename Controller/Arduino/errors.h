#ifndef ERRORS_H
#define ERRORS_H

enum struct Err
{
	Ok = 0,
	WrongHello, // wrong handshake
	UnknownCommand, // unknown command
	CraneDisconected, // argument is crane index
	CraneJamedH, // argument is crane index
	CraneJamedV, // argument is crane index
	PoolDisconected, // argument is pool index
	PoolJamed, // argument is pool index
	LaserHData, // horisontal laser, missing data
	LaserHHeader, // wrong header
	LaserHSignal, // signal strength is too low
	LaserHChecksum, // horizontal laser checksum wrong

	Last // save count of errors
};


const char* errString(Err e);
#endif // ERRORS_H
