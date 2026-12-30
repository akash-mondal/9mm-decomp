#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0xC (never allocated alone)
struct SMapTextureWrite {
    HEADER_INLINE SMapTextureWrite(const boost::intrusive_ptr<glitch::video::ITexture> &, unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, glitch::video::E_BUFFER_MAP_ACCESS); // 0x389e1a
    HEADER_INLINE ~SMapTextureWrite(); // 0x38a7fa
    HEADER_INLINE void reset(const boost::intrusive_ptr<glitch::video::ITexture> &, unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, glitch::video::E_BUFFER_MAP_ACCESS); // 0x3c6d8a

    boost::intrusive_ptr<glitch::video::ITexture> m_texture; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::video::SMapTextureWrite, 0xC); // estimated
AT(glitch::video::SMapTextureWrite, m_texture, 0x0);
AT(glitch::video::SMapTextureWrite, m_unk_8, 0x8);
