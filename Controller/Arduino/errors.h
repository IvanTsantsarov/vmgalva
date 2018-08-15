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


	LaserHInit, // no device id
	LaserHProtocol, // error in dimetix laser protocol
	LaserHLen, // error in data package length
	LaserHID, // wrong device id
	LaserHError, // error in dimetix laser (see subcode)


	LaserVData, // horisontal laser, missing data
	LaserVHeader, // wrong header
	LaserVSignalL, // signal strength is too low
	LaserVSignalH, // signal strength is too high
	LaserVUnreliab, // data measured is unrelaible
	LaserVChecksum, // horizontal laser checksum wrong

	Last // save count of errors
};


const char* errString(Err e, bool isBg = true);
#endif // ERRORS_H
