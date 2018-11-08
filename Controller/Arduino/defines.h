#ifndef DEFINES_H
#define DEFINES_H

#define APP_NAME "vmGalva"

#define VERSION_MAJOR 0
#define VERSION_MINOR 28

#define BAUDRATE 115200

// uncomennt IN_MANIFACTURE to enable direct connection with ethernet
// cable without using a router
// Before that configure control panel pc to manual ip4
// #define NETWORK_DIRECT_CONNECTION 1

#define ETH_PORT 7812
extern unsigned char PLC_MAC[6];
extern unsigned char PLC_IP[4];
extern unsigned char PLCL_IP[4];
extern unsigned char CP_IP[4];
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

#ifndef __PC__
#define SF(__str__) String(F(#__str__))
#define SD(__int__) String(__int__, DEC)
#else
#define SF(__str__) String(#__str__)
#define SD(__int__) String(__int__, DEC)
#endif

#define ABSF(__arg__) if( __arg__ < 0.0f ) __arg__ = -__arg__;
#define ABS(__arg__) if( __arg__ < 0 ) __arg__ = -__arg__;

#define SPACE F(" ")

#endif // DEFINES_H


