#include "glitch/video/SScopedDriverOption.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

glitch::video::SScopedDriverOption::SScopedDriverOption(glitch::video::IVideoDriver *videoDriver, glitch::video::E_VIDEO_DRIVER_OPTION e_VIDEO_DRIVER_OPTION, bool enabled)
{
    m_videoDriver = videoDriver;
    m_unk_4 = e_VIDEO_DRIVER_OPTION;
    bool tmp1 = (videoDriver != 0) != 0;
    if ((((unsigned int)(0 == tmp1)))) {
        m_unk_8 = 0;
        return;
    }
    bool ok = (videoDriver->m_unk_60 & e_VIDEO_DRIVER_OPTION) != 0, tmp3 = (bool)((videoDriver->m_unk_60 & e_VIDEO_DRIVER_OPTION) != 0);
    m_unk_8 = tmp3;
    if (ok != enabled) videoDriver->setOption(e_VIDEO_DRIVER_OPTION, enabled);
}
