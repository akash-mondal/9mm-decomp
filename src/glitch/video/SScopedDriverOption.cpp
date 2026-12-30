#include "glitch/video/SScopedDriverOption.h"
#include "glitch/video/IVideoDriver.h"

DEFINED_IN_HEADER(glitch::video::SScopedDriverOption::SScopedDriverOption(glitch::video::IVideoDriver *videoDriver, glitch::video::E_VIDEO_DRIVER_OPTION option, bool enabled)
    : m_videoDriver(videoDriver), m_unk_4(option), m_unk_8(videoDriver && (videoDriver->m_unk_60 & option) != 0)
{
    if (videoDriver && m_unk_8 != enabled)
        videoDriver->setOption(option, enabled);
})
