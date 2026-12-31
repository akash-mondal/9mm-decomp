#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/SRenderPass.h"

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

    int getIndex(unsigned char technique, unsigned char pass) const { return &m_materialRenderer->getRenderPass(technique, pass) - m_materialRenderer->m_unk_1C; }
    const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> &get(unsigned char technique, unsigned char pass) const { return getMaps()[getIndex(technique, pass)]; }

    // behind the object, one for each render pass of the renderer
    boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *getMaps() const { return reinterpret_cast<boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(const_cast<CMaterialVertexAttributeMap *>(this) + 1); }
    static int getCount(const glitch::video::CMaterialRenderer &renderer)
    {
        const glitch::video::STechnique &last = renderer.m_unk_18[static_cast<unsigned char>(renderer.m_unk_10 - 1)];
        return last.m_renderPass - renderer.m_unk_1C + last.m_unk_4;
    }
    int m_unk_0; // +0x0
    boost::intrusive_ptr<glitch::video::CMaterialRenderer> m_materialRenderer; // +0x4
};
}}
AT(glitch::video::CMaterialVertexAttributeMap, m_unk_0, 0x0);
AT(glitch::video::CMaterialVertexAttributeMap, m_materialRenderer, 0x4);
