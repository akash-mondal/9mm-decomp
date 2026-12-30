#include "glitch/video/SScopedDriverOrientation.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

void glitch::video::SScopedDriverOrientation::reset(glitch::video::IVideoDriver *videoDriver, glitch::video::E_ORIENTATION e_ORIENTATION)
{
    if (m_videoDriver) {
        m_videoDriver->setOrientation(static_cast<glitch::video::E_ORIENTATION>(m_unk_4));
        m_videoDriver = 0;
        m_unk_4 = glitch::video::EO_255;
    }
    if (!videoDriver) {
        return;
    }
    m_videoDriver = videoDriver;
    glitch::video::E_ORIENTATION number = glitch::video::EO_0;
    if (static_cast<unsigned int>((reinterpret_cast<int>(&*videoDriver->m_unk_A0.end()) - reinterpret_cast<int>(&*videoDriver->m_unk_A0.begin())) >> 2) <= 1) {
        number = videoDriver->m_unk_114;
    }
    m_unk_4 = number;
    videoDriver->setOrientation(static_cast<glitch::video::E_ORIENTATION>(e_ORIENTATION));
}
