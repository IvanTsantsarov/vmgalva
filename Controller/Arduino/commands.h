#ifndef COMMANDS_H
#define COMMANDS_H

#define CMD_SIZE 8
// #define HELLO 0x6A15ADADl
#define HELLO 0x501D4DA1l
// Commands are excact 8 bytes long!!!
// ALL arguments are 8 bits, except crane positions

// Command structure on HELLO
// 4 bytes: HELLO define

// Command normal
// 1 byte: enum struct Cmd
// 1 byte: crane/pool id
// 4 bytes: position/status

// Command structure on error:
// 1 byte: enum struct Cmd
// 1 byte: crane ID
// 1 byte: error ID
// 2 bytes: sub error ID
// 2 bytes: device type


enum struct PoolStatus
{
	Error = 0,
	Start,
	Stop,
	Load,
	Free
};


enum struct Cmd
{
	Hello = 1, // system is ready, argument is HELLO definition
	Error, // returns error, argument is error value from "enum Error"

    /// Requesting
    Version, // returns current version of the controller software
    MemFree,	// returns free memory

    /// Configurations
	CraneMinH, // sets crane minimum horizontal distance
	CraneMaxH, // sets crane maximum horizontal distance

	CraneMinV, // sets crane minimum vertical distance
	CraneMaxV, // sets crane maximum horizontal distance

    // Argument of terminal switches config command is a digital input index
    CraneTSwitchUp, // crane vertical term switch (proximity sensor) pin for upper position
    CraneTSwitchMid, // crane vertical term switch (proximity sensor) pin for middle position
    CraneTSwitchDown, // crane vertical term switch (proximity sensor) pin for down position

    // Argument is of Relay config command is relay index
    // horizontal relays
    CraneHRelayPlus,     // inverter crane relay positiv direction
    CraneHRelayMinus,    // inverter crane relay negative direction
    // vertical relays
    CraneVRelayPlus,     //
    CraneVRelayMinus,    //

    CraneRelaySlow,     // inverter crane relay for slow speed - used simelteniously with upper two relays

    /// Actions
	CraneGotoH, // goto horizontal position, argument is position
	CraneGotoV, // goto vertival position, argument is position
	CraneArrivedH, // crane arrived at the destination horizontal position
	CraneArrivedV, // crane arrived at the destination vertical position

	CraneStop, // stops crane and returns CraneArrivedH or CraneArrivedV depending on movement

	CraneMoveH, // starn moving horizotanly. Argument is -1, 0, 1. 0 is stop
	CraneMoveV, // starn moving verticaly. Argument is -1, 0, 1. 0 is stop

	CraneH, // returns crane horizontal position
	CraneV, // returns crane vertical position

    /// Pools
    Pool, // returns PoolStatus enum

    /// Simulation
	Simulation, // starts/stops simulation, argument is boolean (int 1/0)
	SimulationSpeed // set simulation speed, argument is float (speed koef)
};


#endif // COMMANDS_H
