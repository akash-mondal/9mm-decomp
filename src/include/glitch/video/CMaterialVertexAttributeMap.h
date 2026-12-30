#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x8 (never allocated alone)
struct CMaterialVertexAttributeMap {
    CMaterialVertexAttributeMap(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &, const boost::intrusive_ptr<const glitch::video::CVertexStreams> &); // 0x3a5aea
    CMaterialVertexAttributeMap(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &); // 0x3a5b72
    ~CMaterialVertexAttributeMap(); // 0x3a5cac
    void set(unsigned char, unsigned char, const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> &); // 0x3a5a8e
    static glitch::video::CMaterialVertexAttributeMap *allocateBase(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &); // 0x3a5bd2
    static boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> allocate(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &, const boost::intrusive_ptr<const glitch::video::CVertexStreams> &); // 0x3a5c10
    static boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> allocate(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &); // 0x3a5c62

    int m_unk_0; // +0x0
    boost::intrusive_ptr<glitch::video::CMaterialRenderer> m_materialRenderer; // +0x4
};
}}
SIZE_IS(glitch::video::CMaterialVertexAttributeMap, 0x8); // estimated
AT(glitch::video::CMaterialVertexAttributeMap, m_unk_0, 0x0);
AT(glitch::video::CMaterialVertexAttributeMap, m_materialRenderer, 0x4);
