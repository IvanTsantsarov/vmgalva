#include "defines.h"


// uncomennt IN_MANIFACTURE to enable direct connection with ethernet
// cable without using a router
// Before that configure control panel pc to manual ip4
//#define IN_MANIFACTURE 1

// CON = CONTROLER on arduino PLC
// CONL = CONTROLER on local pc with emulator, where server is started
// SRV = SERVER station
// ETH = Common for both
unsigned char CON_MAC[6] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
unsigned char ETH_MASK[4] = { 255, 255, 255, 0 };
unsigned char ETH_DNS[4] = { 8, 8, 8, 8 };
unsigned char CONL_IP[4] = { 127, 0, 0, 1 };

#ifndef IN_MANIFACTURE
unsigned char CON_IP[4] = { 192, 168, 0, 100 };
unsigned char SRV_IP[4] = { 192, 168, 0, 254 };
unsigned char ETH_GW[4] = { 192, 168, 0, 1 };
#else
#pragma message("Warning! Building in Release will change IP for direct connection to controller!")
unsigned char CON_IP[4] = { 192, 168, 1, 100 };
unsigned char SRV_IP[4] = { 192, 168, 1, 254 };
unsigned char ETH_GW[4] = { 192, 168, 1, 1 };
#endif
