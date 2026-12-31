#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/dimension2d.h"

namespace glitch { namespace video {
// size about 0x14 (never allocated alone)
struct IRenderBuffer : glitch::IReferenceCounted {
    IRenderBuffer(glitch::video::E_PIXEL_FORMAT format, const glitch::core::dimension2di &size) : glitch::IReferenceCounted(0), m_unk_8(format), m_unk_C(size) {}
    HEADER_IMPLICIT(virtual ~IRenderBuffer();) // slot +0x00 0x382188
    virtual void unbind() = 0; // slot +0x0C

    glitch::video::E_PIXEL_FORMAT m_unk_8; // +0x8
    glitch::core::dimension2di m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::video::IRenderBuffer, 0x14); // estimated
AT(glitch::video::IRenderBuffer, m_unk_8, 0x8);
AT(glitch::video::IRenderBuffer, m_unk_C, 0xC);
