#ifndef COMMANDS_H
#define COMMANDS_H

#define CMD_SIZE 8
// #define HELLO 0x6A15ADADl
#define HELLO 0x501D4DA1l
// Commands are excact 8 bytes long!!!

// Command structure on HELLO
// 4 bytes: HELLO define

// Command normal
// 1 byte: enum struct Cmd
// 1 byte: crane/pool id (or cranes count in Cmd::CranesCount)
// 6 bytes: data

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
    /// Not requiring crane commands
    Hello = 1, // system is ready, argument is HELLO definition
    Error, // returns error, argument is error value from "enum Error"
    Restart, // restart/reset controller
    Pause, // pause line - argument is boolean
    Alive, // just to show it's alive
    SetupEnd, // End of sending params

    /// Requesting
    Version, // returns current version of the controller software
    MemFree, // returns free memory
    LaserGet, // measure horizontal distance to laser

    // send text messages (logs) from PLC to PC
    Log, // begin of text message, argument is log length (uint16)

    /// Configurations
    CranesCount, // sets count of cranes (index is the count)
    CraneMinDist, // set horiz collision distance between 2 cranes
    CraneMinDistOk, // set additional horiz collision distance between 2 cranes, after blocked crane is free

    /// Pools
    Pool, // returns PoolStatus enum

    /// Simulation
    Simulation, // starts/stops simulation, argument is boolean (int 1/0)
    SimulationSpeed, // set simulation speed, argument is float (speed koef)

    CraneIndexRequired, // Not a command - just to say that next commands required a valid crane index

    CraneMinH, // sets crane minimum horizontal distance
    CraneMaxH, // sets crane maximum horizontal distance
    CraneMinV, // sets crane minimum vertical distance
    CraneMaxV, // sets crane maximum horizontal distance

    CraneWidth, // sets crane width (to avoid collision)

    CraneDistSlowH, // sets crane horizontal distance to slowdown
    CraneDistStopH, // sets crane horizontal distance to stop
    CraneDistSlowV, // sets crane vertical distance to slowdown
    CraneDistStopV, // sets crane vertical distance to stop

    CraneSpeedH, // sets crane horizontal speed in mm per second
    CraneSpeedV, // sets crane vertical speed in mm per second

    CraneSimHA, // set crane simulation acceleration horizontal
    CraneSimVA, // set crane simulation acceleration vertical
    CraneSimHF, // set crane simulation friction horizontal
    CraneSimVF, // set crane simulation friction vertical

    // sent to/from controller to recieve real laser distance
    CraneRealH, // returns real (in case of secondary laser) crane horizontal position
    CraneRealV, // returns real crane vertical position, but no used

    // sent to controller only
    CraneIsPrimary, // set is primary
    CraneIsOposite, // set is oposite (to primary)
    CraneDistP, // set distance to common pool (primary distance)
    CraneDistS, // set distance to common pool (real distance of current laser)
    CraneCorrection, // set distance correction (added to measured distance)

    // set adaptive stop on/off 4 arguments:
    // 1. Enable/disable adaptation - 1 byte
    // 2. Min distance for adaptation - 2 bytes
    // 3. Error acceptable for adaptation - 1 byte
    // 4. Minimal step for adaptation - 1 byte
    // first argument is boolean, and the others are in mm
    CraneAdaptiveH,
    CraneAdaptiveV,

    CraneSetFast, // set crane initial fast/slow movement in manual mode (boolean arg)

    CraneLaserH, // contains device id of the laser
    CraneLaserV, // contains device id of the laser

    CraneSwitchesCountH, // contains count of horizontal switchs
    CraneSwitchH, // crane index, switch pos
    // same as upper two commands
    CraneSwitchesCountV,
    CraneSwitchV, //

    // Argument is of Relay config command is relay index
    // horizontal relays in sequence min_h, plus_h, min_v, plus_v, slow
    CraneDrivers,     // inverter crane relay positiv direction

    /// Actions

    CraneMoveH, // starn moving horizotanly. Argument is -1, 0, 1. zero is stop
    CraneMoveV, // starn moving verticaly. Argument is -1, 0, 1. 0 is stop
    CraneGotoH, // goto horizontal position, argument is position
    CraneGotoV, // goto vertival position, argument is position
    CraneMoveFast, // argument is boolean
    CraneStop, // stops crane and returns CraneArrivedH or CraneArrivedV depending on movement

    /// Notifications
    CraneArrivedH, // crane arrived at the destination horizontal position
    CraneArrivedV, // crane arrived at the destination vertical position

    CraneH, // returns crane horizontal position
    CraneV, // returns crane vertical position

    CraneDriverH, // returns horizorntal driver (inverter) state
    CraneDriverV, // returns vertical driver (inverter) state

    CraneStopNow, // stop immediately crane

    CraneLeftCollision, // crane waiting to avoid left crash
    CraneRightCollision,  // crane waiting to avoid right crash

    SwitchVOn,  // vert switch on, sub arg is switch index
    SwitchVOff,  // vert switch off, sub arg is switch index
    SwitchHOn,  // horiz switch on, sub arg is switch index
    SwitchHOff,  // horiz switch off, sub arg is switch index

    SerialSpy, // enable/disable port monitoring and sends data from monitored serial port
    SerialSend, // send on serial port a string (from the tablet)

    DeviceTest, // test horizontal/vertical device. If its laser - pointer on for example
};


#endif // COMMANDS_H


