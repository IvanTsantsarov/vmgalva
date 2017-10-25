#ifndef COMMANDS_H
#define COMMANDS_H

#define BAUDRATE 115200

#define HELLO 0x6A15ADAD

#define CMD_SIZE 5

#define ALIVE_TIMEOUT 3000

#define CRANE_MAX_X 2200
#define CRANE_MAX_Y 130

#define SIM_CRANE_VX 0.001f
#define SIM_CRANE_VY 0.001f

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
	Error, // Error, argument is error value from "enum Error"

	CraneMoveHP, // Horisontal plus
	CraneMoveHM, // Horisontal minus

	CraneMoveVP, // Vertical plus
	CraneMoveVM, // Vertical minus

	CraneStopH, // stop horizontal movement
	CraneStopV, // stop vertical movement

	CraneH, // crane horizontal position
	CraneV, // crane vertical position

	PoolStart, // pool started, argument is pool index
	PoolStop, // pool stopped, argument is pool index
	PoolLoaded, // pool loaded with producion, argument is pool index
	PoolFree, // pool set free from production, argument is pool index
};


#endif // COMMANDS_H
