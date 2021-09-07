#ifndef DEVICE_H
#define DEVICE_H

#include "includes.h"

class Device
{
public:
    enum struct Type
    {
        None = 0,
        Proximity,
        TSwitch,

        LidarTF,
        DimetixDLS,
        LaseELD_P,
        Unknown,
    };
private:
    Type mType = Type::None;
    uint8_t mId = 0;
    static uint8_t mIdGlobal;


public:
    Device(Type type){ mType = type; mId = mIdGlobal ++; }
    Type type(){ return mType; }
    int id(){ return mId; }
    void changeId(int id) { mId = id; }
#ifdef __PC__
    const char* subErrorString(unsigned short suberror);
    static const char* subErr(Device::Type type, unsigned short suberror);
#endif
    const char* getName();
    static const char* name(Device::Type type);

    virtual bool test(){ return false; }
};

extern const char gDeviceNames[][30];

#endif // DEVICE_H


