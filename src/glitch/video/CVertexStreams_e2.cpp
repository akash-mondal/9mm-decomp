#include "glitch/video/CVertexStreams.h"
#include "functions.h"
#include "globals.h"

boost::intrusive_ptr<glitch::video::CVertexStreams> glitch::video::CVertexStreams::allocate(unsigned int value)
{
    value |= 1;
    unsigned char i = 0;
    unsigned int number = 1, v4, v3 = value;
    while (v3) {
        if (v3 & number) {
            i++;
            v3 &= ~number;
        }
        number *= 2;
    }
    unsigned char i2 = 0;
    unsigned int number2 = 2;
    v4 = value;
    while (v4 & 0x1fffe) {
        if (v4 & number2) {
            i2++;
            v4 &= ~number2;
        }
        number2 *= 2;
    }
    return allocate(0, value, i2, i, 0, 0);
}
