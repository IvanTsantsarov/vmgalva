#ifndef ERRORS_H
#define ERRORS_H

enum struct Err
{
    Ok = 0,
    WrongHello, // wrong handshake
    UnknownCommand, // unknown command
    DeviceNoID, // no id of the device
    CraneDisconected, // argument is crane index
    CraneJamedH, // argument is crane index
    CraneJamedV, // argument is crane index
    CraneOpTimeout, // crane operation timeout
    PoolDisconected, // argument is pool index
    PoolJamed, // argument is pool index
    LaserNotFound, // laser not founded
    LaserInit, // laser error initialisation
    LaserProtocol, // error in laser protocol
    LaserChecksum, // laser checksum of the package wrong
    LaserLen, // error in data package length
    LaserID, // wrong device id
    LaserSignalL, // laser signal too low
    LaserSignalH, // laser signal too hight
    LaserUnreliab, // laser signal unrelaible
    LaserError, // error in specific laser (see subcode)
    LaserNoSignal, // no signal from laser
    LaserTimeout, // trying to read from laser , but timeout expired
    SwitchNull, // requested switch doesnt exist
    SwitchMultiple, // multiple switches triggered
    SetupError, // error during setup

    Last // save count of errors
};


const char* errString(Err e);
#endif // ERRORS_H


