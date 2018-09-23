#ifndef DEFINES_H
#define DEFINES_H

#define NAME "Galva"

#define VERSION_MAJOR 0
#define VERSION_MINOR 5

#define BAUDRATE 115200

#define ETH_PORT 7812
extern unsigned char CON_MAC[6];
extern unsigned char CON_IP[4];
extern unsigned char CONL_IP[4];
extern unsigned char SRV_IP[4];
extern unsigned char ETH_GW[4];
extern unsigned char ETH_MASK[4];
extern unsigned char ETH_DNS[4];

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

#define CRANES_COUNT 1 // or 2


#define CRANE1_PIN_LEFT     0
#define CRANE1_PIN_RIGHT    1
#define CRANE1_PIN_HFAST    2
#define CRANE1_PIN_UP       3
#define CRANE1_PIN_DOWN     4
#define CRANE1_PIN_VFAST    5

#endif // DEFINES_H
