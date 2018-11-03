#include "device.h"
#include "includes.h"

#ifdef __PC__
const char *Device::subErr(Device::Type type, unsigned short suberror)
{
    if( Type::DimetixDLS == type)
    {
        switch(suberror)
        {
                case 0: return    "No error";
                case 203 : return "Wrong syntax in command, prohibited parameter in command entry or non-valid result" ;
                case 210 : return "Not in tracking mode, start tracking mode first" ;
                case 211 : return "Sampling too fast, set the sampling time to a larger value" ;
                case 212 : return "Command cannot be executed, because tracking mode is active, first use command sNc to stop tracking mode" ;
                case 220 : return "Communication error, check configuration settings" ;
                case 230 : return "Distance value overflow caused by wrong user configuration. Change user offset (and/or user gain)" ;
                case 231 : return "Wrong mode for digital input status read, activate DI1" ;
                case 232 : return "Digital output 1 cannot be set if configured as digital input" ;
                case 233 : return "Number cannot be displayed. (Check output format)" ;
                case 234 : return "Distance out of range" ;
                case 236 : return "Digital output manual mode cannot be activated when configured as digital input" ;
                case 252 : return "Temperature too high (contact Dimetix if error occurs at room temperature)" ;
                case 253 : return "Temperature too low (contact Dimetix if error occurs at room temperature)" ;
                case 254 : return "Bad signal from target, It takes too long to measure according distance. Use white surface or reflective target." ;
                case 255 : return "Received signal too weak or target lost in moving target characteristic (Use different target and distances, if the problem persists, please contact Dimetix)" ;
                case 256 : return "Received signal too strong (Use different target and distances, if the problem persists, please contact Dimetix)" ;
                case 258 : return "Power supply voltage is too high" ;
                case 259 : return "Power supply voltage is too low" ;
                case 260 : return "Distance cannot be calculated because of ambiguous targets. Use clearly defined targets to measure the distance." ;
                case 263 : return "Too much light, use only Dimetix reflective target plate. In moving target characteristic, distance jump occured " ;
                case 264 : return "Too much light, measuring on reflective targets not possible" ;
                case 330 : return "Acceleration of the target too strong or distance jump (in moving target characteristic only)" ;
                case 331 : return "Over speed of target (in moving target characteristic only)" ;
                case 360 : return "Configured measuring time is too short, set longer time or use 0" ;
                case 361 : return "Configured measuring time is too long, set shorter time" ;
                default:   return "Unknown error";
        }
    }

    return "";
}

const char *Device::subErrorString(unsigned short suberror)
{
    return Device::subErr(mType, suberror);
}

#endif

const char gDeviceNames[][30] PROGMEM =
{
    "None",
    "Proximity",
    "Sim. laser",
    "T-Switch",
    "Lidar TF",
    "Dimetix DLS",
    "Lase ELD P",
    "Unknown"
};

const char *Device::name(Device::Type type)
{
    switch(type)
    {
    case Device::Type::None: return "None";
    case Device::Type::Proximity: return "Proximity";
    case Device::Type::LaserSim: return "Sim. laser";
    case Device::Type::TSwitch: return "T-Switch";
    case Device::Type::LidarTF: return "Lidar TF";
    case Device::Type::DimetixDLS: return "Dimetix DLS";
    case Device::Type::LaseELD_P: return "Lase ELD P";
    case Device::Type::Unknown: return "Unknown";
    }

    return "";
}

const char *Device::getName()
{
    return Device::name(mType);
}




