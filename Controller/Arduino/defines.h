#ifndef DEFINES_H
#define DEFINES_H

#define VERSION_MAJOR 0
#define VERSION_MINOR 2

#define BAUDRATE 115200


#define SEND_INFO_TIMEOUT 10
#define LOOP_TIMEOUT 10

#define SIM_CRANE_V 0.5f

#define SIM_CRANE1_X 400
#define SIM_CRANE2_X 1910

enum CraneIndex
{
    Invalid = -1,
    Front = 0,
    Back = 1,
};

#define CRANES_COUNT 2

#endif // DEFINES_H
