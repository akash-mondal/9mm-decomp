#include "glitch/video/C2DDriver.h"
#include "glitch/core/position2d.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "functions.h"
#include "globals.h"

void glitch::video::C2DDriver::draw2DImage(glitch::video::IVideoDriver *videoDriver, const boost::intrusive_ptr<glitch::video::ITexture> &intrusive_ptr2, const glitch::core::position2d<int> &position2d2, const glitch::core::recti &recti2, const glitch::core::recti *recti3, glitch::video::SColor color, bool enabled)
{
    videoDriver->m_device->m_c2DDriver->draw2DImage(intrusive_ptr2, position2d2, recti2, recti3, color, enabled);
}

glitch::video::C2DDriver::~C2DDriver()
{
}
