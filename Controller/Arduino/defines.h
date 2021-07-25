#ifndef DEFINES_H
#define DEFINES_H

#define APP_NAME "vmGalva"

#define BAUDRATE 115200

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
#define PLC_SILENCE_TIMEOUT 3000
#define PC_SILENCE_TIMEOUT 5000
#define PC_SILENCE_TIMEOUT_RESTART 500000

#define SIM_CRANE_V 0.5f

#define SIM_CRANE1_X 400
#define SIM_CRANE2_X 1910

#define CRANE_MIN_DIST 200
#define CRANE_MIN_DIST_OK 400


#ifndef __PC__
#define SF(__str__) String(F(#__str__))
#define SD(__int__) String(__int__, DEC)
#else
#define SF(__str__) String(#__str__)
#define SD(__int__) String(__int__, DEC)
#endif

#define ABSF(__arg__) if( __arg__ < 0.0f ) __arg__ = -__arg__;
#define ABS(__arg__) if( __arg__ < 0 ) __arg__ = -__arg__;
#define FABS(__arg__) ( __arg__ < 0.0f ? -__arg__ : __arg__)

#define FCAST(__arg__) static_cast<float>(__arg__)
#define ICAST(__arg__) static_cast<int>(__arg__)
#define UCAST(__arg__) static_cast<unsigned int>(__arg__)



#define SPACE F(" ")

// use it outside of the class
#define INCREMENT_ENUM_OPERATOR(__type__) \
inline __type__& operator ++(__type__& op, int) { \
    int i = static_cast<int>(op) + 1; \
    op = static_cast<__type__>(i); \
    return op; \
}

#define IN_RANGE(__value__, __array_size__) (0 <= (__value__) &&  __array_size__ > (__value__))

#endif // DEFINES_H


