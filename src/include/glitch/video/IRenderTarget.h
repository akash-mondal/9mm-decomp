#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/rect.h"
#include "glitch/core/position2d.h"

namespace glitch { namespace video {
// size about 0x2C (never allocated alone)
struct IRenderTarget : glitch::IReferenceCounted {
    enum E_ATTACHMENT_TYPE { EAT_0 = 0 }; // values seen in the code, names unknown
    HEADER_INLINE virtual ~IRenderTarget() HEADER_EMPTY_BODY // slot +0x00 0x3af990
    virtual void setViewport(const glitch::core::recti &); // slot +0x0C 0x3af8ea
    virtual void bind() = 0; // slot +0x10
    virtual void unbind() = 0; // slot +0x14

    IRenderTarget(glitch::video::IVideoDriver *, const glitch::core::dimension2di &); // 0x3af898

    glitch::video::IVideoDriver *m_videoDriver; // +0x8
    glitch::core::dimension2di m_unk_C; // +0xC
    glitch::core::position2d<int> m_unk_14; // +0x14
    glitch::core::recti m_unk_1C; // +0x1C, the viewport
};
}}
SIZE_IS(glitch::video::IRenderTarget, 0x2C); // estimated
AT(glitch::video::IRenderTarget, m_videoDriver, 0x8);
AT(glitch::video::IRenderTarget, m_unk_14, 0x14);
