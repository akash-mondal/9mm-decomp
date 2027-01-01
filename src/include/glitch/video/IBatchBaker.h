#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace video {
// the interface of CGenericBaker and CParticleSystemBaker: writes geometry of several objects into one buffer
struct IBatchBaker : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IBatchBaker() HEADER_EMPTY_BODY
    explicit IBatchBaker(int references = 0) : glitch::IReferenceCounted(references) {}

    virtual void bake(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, const glitch::video::CMaterial *, unsigned char, const unsigned char *, const boost::intrusive_ptr<glitch::video::CVertexStreams> &, glitch::video::CPrimitiveStream &, const glitch::video::CMaterial *, const unsigned char *, const glitch::video::IVideoDriver *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const = 0; // slot +0x0C
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getBatchMaterial(const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned char) const = 0; // slot +0x10
    virtual const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> &getVertexAttributeMap() const = 0; // slot +0x14
    virtual void configureAppendBuffer(const boost::intrusive_ptr<glitch::scene::CAppendMeshBuffer> &) const = 0; // slot +0x18
    virtual bool isCompatible(const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned char) const = 0; // slot +0x1C
};
}}
