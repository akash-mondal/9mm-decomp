#include "functions.h"
#include "globals.h"
#include "glitch/video/CNullDriver.h"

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

void glitch::video::CNullDriver::CTexture::generateMipmapsImpl()
{
}

void glitch::video::CNullDriver::CTexture::unbindImpl()
{
}

bool glitch::video::CNullDriver::CTexture::bindImpl(bool enabled)
{
    m_unk_2C = m_unk_2C & 0xfffc;
    return 0;
}

glitch::video::CNullDriver::CTexture::~CTexture()
{
}
