#ifndef DEFINES_H
#define DEFINES_H

#define BAUDRATE 115200

#define SEND_INFO_TIMEOUT 10
#define LOOP_TIMEOUT 10

#define SIM_CRANE_V 0.5f

#define SIM_CRANE1_X 100
#define SIM_CRANE2_X 1670

enum struct CraneIndex
{
        Front = 0,
        Back = 1
};

#define CRANES_COUNT 2

#endif // DEFINES_H
