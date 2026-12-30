#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size 0x24
struct CVertexAttributeMap {
    CVertexAttributeMap(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, unsigned int, const unsigned char *, bool); // 0x3a594a
    CVertexAttributeMap(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &); // 0x3a59ec
    void set(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, unsigned int, const unsigned char *, bool); // 0x3a58ca

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    unsigned short m_unk_20; // +0x20
};
}}
SIZE_IS(glitch::video::CVertexAttributeMap, 0x24);
AT(glitch::video::CVertexAttributeMap, m_unk_0, 0x0);
AT(glitch::video::CVertexAttributeMap, m_unk_10, 0x10);
AT(glitch::video::CVertexAttributeMap, m_unk_20, 0x20);
