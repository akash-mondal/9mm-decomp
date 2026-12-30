#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

#include "glitch/video/IVideoDriver.h"

namespace glitch { namespace video {
// size about 0x8 (never allocated alone)
struct SScopedDriverOrientation {
    SScopedDriverOrientation() : m_videoDriver(0), m_unk_4(EO_255) {}
    ~SScopedDriverOrientation()
    {
        if (m_videoDriver)
            m_videoDriver->setOrientation(m_unk_4);
    }
    HEADER_INLINE void reset(glitch::video::IVideoDriver *, glitch::video::E_ORIENTATION); // 0x38426a

    glitch::video::IVideoDriver *m_videoDriver; // +0x0
    glitch::video::E_ORIENTATION m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::video::SScopedDriverOrientation, 0x8); // estimated
AT(glitch::video::SScopedDriverOrientation, m_videoDriver, 0x0);
AT(glitch::video::SScopedDriverOrientation, m_unk_4, 0x4);
