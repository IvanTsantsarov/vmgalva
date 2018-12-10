#include "defines.h"

// uncomennt NETWORK_DIRECT_CONNECTION to enable direct connection with ethernet
// cable without using a router on the static ip
// Before that configure control panel pc to manual ip4
// #define NETWORK_DIRECT_CONNECTION 1

// PLC = CONTROLER on arduino PLC
// PLCL = CONTROLER on local pc with emulator, where server is started
// CP = Control pannel
// ETH = Common for both

unsigned char PLC_MAC[6] = { 00, 78, 12, 16, 47, 01 };
unsigned char PLCL_IP[4] = { 127, 0, 0, 1 };

#ifndef NETWORK_DIRECT_CONNECTION
#pragma message("Building in ROUTER connection mode")
unsigned char PLC_IP[4] = { 192, 168, 10, 150 };
unsigned char CP_IP[4] = { 192, 168, 10, 151 };
unsigned char ETH_GW[4] = { 192, 168, 0, 1 };
unsigned char ETH_DNS[4] = { 8, 8, 8, 8 };
unsigned char ETH_MASK[4] = { 255, 255, 255, 0 };
#else
#pragma message("Building in DIRECT connection mode")
unsigned char CP_IP[4] = { 10, 0, 0, 2 };
unsigned char PLC_IP[4] = { 10, 0, 0, 1 };
unsigned char ETH_GW[4] = { 10, 0, 0, 0 };
unsigned char ETH_DNS[4] = { 10, 0, 0, 0 };
unsigned char ETH_MASK[4] = { 255, 0, 0, 0 };
#endif


// for using direct connection in Control panel (PC)
// on Linux must be added to "etc/network/interfaces"
// these lines:

//auto <interface name>
//iface <interface name> inet static
//    address <CP_IP>
//    netmask <ETH_MASK>
//    network <network addres>
//    broadcast <broad cast>
//    gateway <ETH_GW>

// for example:

//auto eth0
//iface eth0 inet static
//    address 10.0.0.2
//    netmask 255.0.0.0
//    network 10.0.0.0
//    broadcast 10.0.0.255
//    gateway 10.0.0.0

// or just use Network manager GUI (Ubuntu >= 18.10) and then:
// $sudo /etc/init.d/network-manager restart

