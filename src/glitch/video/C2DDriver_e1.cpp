#include "glitch/video/C2DDriver.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "functions.h"
#include "globals.h"

void glitch::video::C2DDriver::draw2DRectangle(glitch::video::IVideoDriver *videoDriver, glitch::video::SColor color, const glitch::core::recti &recti2, const glitch::core::recti *recti3)
{
    videoDriver->m_device->m_c2DDriver->draw2DRectangle(color, recti2, recti3);
}
