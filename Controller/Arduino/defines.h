#ifndef DEFINES_H
#define DEFINES_H

#define NAME F("vmGalva")

#define VERSION_MAJOR 0
#define VERSION_MINOR 19

#define BAUDRATE 115200

// uncomennt IN_MANIFACTURE to enable direct connection with ethernet
// cable without using a router
// Before that configure control panel pc to manual ip4
 #define IN_MANIFACTURE 1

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
#define ETHERNET_SILENCE_TIMEOUT 1000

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

#define SFS(__str__) String(F(#__str__))
#define SF(__str__) String(F(__str__))
#define SD(__int__) String(__int__, DEC)

#endif // DEFINES_H
