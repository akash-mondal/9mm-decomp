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
    unsigned char m_unk_4[30]; // +0x4, the stream of every vertex attribute, 0xff: none
};
}}
SIZE_IS(glitch::video::CVertexAttributeMap, 0x24);
AT(glitch::video::CVertexAttributeMap, m_unk_0, 0x0);
