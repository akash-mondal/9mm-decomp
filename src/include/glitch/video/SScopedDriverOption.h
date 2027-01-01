#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IVideoDriver.h"

namespace glitch { namespace video {
// size about 0xC (never allocated alone)
struct SScopedDriverOption {
    HEADER_INLINE SScopedDriverOption(glitch::video::IVideoDriver *videoDriver, glitch::video::E_VIDEO_DRIVER_OPTION option, bool enabled)
    HEADER_BODY(: m_videoDriver(videoDriver), m_unk_4(option), m_unk_8(videoDriver && (videoDriver->m_unk_60 & option) != 0)
    {
        if (videoDriver && m_unk_8 != enabled)
            videoDriver->setOption(option, enabled);
    }) // 0x398858
    // puts the old value back before the end of the scope
    FORCE_INLINE void restore()
    {
        if (m_videoDriver) {
            if (m_unk_8 != m_videoDriver->getOption(m_unk_4))
                m_videoDriver->setOption(m_unk_4, m_unk_8);
            m_videoDriver = 0;
        }
    }
    FORCE_INLINE ~SScopedDriverOption()
    {
        if (m_videoDriver && m_unk_8 != m_videoDriver->getOption(m_unk_4))
            m_videoDriver->setOption(m_unk_4, m_unk_8);
    }

    glitch::video::IVideoDriver *m_videoDriver; // +0x0
    glitch::video::E_VIDEO_DRIVER_OPTION m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    char pad_9[3]; // +0x9
};
}}
SIZE_IS(glitch::video::SScopedDriverOption, 0xC); // estimated
AT(glitch::video::SScopedDriverOption, m_videoDriver, 0x0);
AT(glitch::video::SScopedDriverOption, m_unk_8, 0x8);
