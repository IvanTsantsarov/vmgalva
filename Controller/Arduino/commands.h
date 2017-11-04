#ifndef COMMANDS_H
#define COMMANDS_H

#define CMD_SIZE 5
#define HELLO 0x6A15ADAD
// Commands are excact 5 bytes long!!!
// ALL arguments are 8 bits, except crane positions

enum Err
{
	Ok = 0,
	UnknownCommand, // unknown command
	CraneDisconected, // argument is crane index
	CraneJamedH, // argument is crane index
	CraneJamedV, // argument is crane index
	PoolDisconected, // argument is pool index
	PoolJamed // argument is pool index
};

enum Cmd
{
	Hello = 1, // system is ready, argument is HELLO definition
	Error, // returns error, argument is error value from "enum Error"

	CraneMinH, // sets crane minimum horizontal distance
	CraneMaxH, // sets crane maximum horizontal distance

	CraneMinV, // sets crane minimum vertical distance
	CraneMaxV, // sets crane maximum horizontal distance

	CraneGotoH, // goto horizontal position, argument is position
	CraneGotoV, // goto vertival position, argument is position
	CraneArrivedH, // crane arrived at the destination horizontal position
	CraneArrivedV, // crane arrived at the destination vertical position

	CraneStop, // stops crane and returns CraneArrivedH or CraneArrivedV depending on movement

	CraneMoveH, // starn moving horizotanly. Argument is -1, 0, 1. 0 is stop
	CraneMoveV, // starn moving verticaly. Argument is -1, 0, 1. 0 is stop

	CraneH, // returns crane horizontal position
	CraneV, // returns crane vertical position

	PoolStart, // returns pool started, argument is pool index
	PoolStop, // returns pool stopped, argument is pool index
	PoolLoad, // returns pool loaded with producion, argument is pool index
	PoolFree, // returns pool set free from production, argument is pool index

	Simulation, // starts/stops simulation, argument is boolean (int 1/0)
	SimulationSpeed // set simulation speed, argument is float (speed koef)
};


#endif // COMMANDS_H
