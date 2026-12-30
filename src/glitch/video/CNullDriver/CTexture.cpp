#include "functions.h"
#include "globals.h"

bool glitch::video::CNullDriver::CTexture::getMappedPtr() const
{
    return 0;
}

void glitch::video::CNullDriver::CTexture::unmapImpl() const
{
}

void *glitch::video::CNullDriver::CTexture::mapImpl(unsigned char value, glitch::video::E_TEXTURE_CUBE_MAP_FACE e_TEXTURE_CUBE_MAP_FACE, unsigned char value2)
{
    return 0;
}
