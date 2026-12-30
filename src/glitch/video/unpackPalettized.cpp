#include "functions.h"
#include "globals.h"

bool glitch::video::pixel_format::unpackPalettized(const void *data, unsigned char value, glitch::video::E_PIXEL_FORMAT e_PIXEL_FORMAT, const void *data2, void *data3, unsigned int value2, unsigned int value3, bool enabled)
{
    unsigned int number = glitch::video::pixel_format::computePitch(static_cast<glitch::video::E_PIXEL_FORMAT>(e_PIXEL_FORMAT), value2);
    return glitch::video::pixel_format::unpackPalettized(data, (value2 * value + 7) >> 3, value, static_cast<glitch::video::E_PIXEL_FORMAT>(e_PIXEL_FORMAT), data2, data3, number, value2, value3, enabled);
}
