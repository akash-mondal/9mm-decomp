#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "glitch/video/IBatchBaker.h"

namespace glitch { namespace video {
// size 0x18
struct CGenericBaker : glitch::video::IBatchBaker {
    HEADER_INLINE virtual ~CGenericBaker() HEADER_EMPTY_BODY // slot +0x00 0x3ae830
    virtual void bake(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, const glitch::video::CMaterial *, unsigned char, const unsigned char *, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, glitch::video::CPrimitiveStream &, const glitch::video::CMaterial *, const unsigned char *, const glitch::video::IVideoDriver *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const; // slot +0x0C 0x3ad972
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getBatchMaterial(const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned char) const; // slot +0x10 0x3ada3c
    virtual const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> &getVertexAttributeMap() const; // slot +0x14 0x3ad68e
    virtual void configureAppendBuffer(const boost::intrusive_ptr<glitch::scene::CAppendMeshBuffer> &) const; // slot +0x18 0x3ad832
    virtual bool isCompatible(const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned char) const; // slot +0x1C 0x3ad936

    CGenericBaker(const glitch::video::IShader *); // 0x3ad7ae
    void initParameters(const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned char) const; // 0x3ad69a

    const glitch::video::IShader *m_shader; // +0x8
    boost::intrusive_ptr<glitch::video::CVertexAttributeMap> m_vertexAttributeMap; // +0xC
    unsigned short m_unk_10; // +0x10
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::video::CGenericBaker, 0x18);
AT(glitch::video::CGenericBaker, m_shader, 0x8);
AT(glitch::video::CGenericBaker, m_unk_14, 0x14);
