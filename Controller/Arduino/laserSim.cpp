#include "laserSim.h"

LaserSim::LaserSim(uint8_t deviceID) :
    Laser(Device::Type::LaserSim, deviceID, LaserSim_SERIAL_ID, (uint8_t*)LaserSim_FOOTER, LaserSim_FOOTER_LEN, LaserSim_BYTES_NUM)
{

}


