#ifndef COMMANDS_H
#define COMMANDS_H

#define BAUDRATE 9600

#define HELLO 0xBABE

#define BUFFER_SIZE 5

#define ALIVE_TIMEOUT 1000

// ALL arguments are 8 bits, except crane positions

enum Err
{
	Ok = 0,
	CraneDisconected, // argument is crane index
	CraneStoppedH, // argument is crane index
	CraneStoppedV, // argument is crane index
	PoolDisconected, // argument is pool index
	PoolJamed // argument is pool index
};

enum Cmd
{
	Hello = 0, // system is ready, argument is HELLO definition
	Alive,	// the other is connected and alive, no argument
	Error, // Error, argument is error value from "enum Error"

	CraneMoveHP, // Horisontal plus, argument is crane index
	CraneMoveHM, // Horisontal minus, argument is crane index

	CraneMoveVP, // Vertical plus, argument is crane index
	CraneMoveVM, // Vertical minus, argument is crane index

	CraneStopH, // stop horizontal movement, argument is crane index
	CraneStopV, // stop vertical movement, argument is crane index

	CraneH, // crane horizontal position, argument is 4bytes float
	CraneV, // crane vertical position, argument is 4bytes float
};


#endif // COMMANDS_H
