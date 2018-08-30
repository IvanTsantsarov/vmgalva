#ifndef DEVICE_H
#define DEVICE_H


class Device
{
public:
    enum struct Type
    {
        None = 0,
        LaserSim,
        Proximity,
        LidarTF,
        DimetixDLS,
        LaseELD_P,
        Unknown
    };
private:
    Type mType = Type::None;


public:
    Device(Type type){ mType = type; }
    Type type(){ return mType; }
#ifdef __PC__
    const char* subErrorString(unsigned short suberror);
    static const char* subErr(Device::Type type, unsigned short suberror);

    const char* getName();
    static const char* name(Device::Type type);
#endif
};

#endif // DEVICE_H
