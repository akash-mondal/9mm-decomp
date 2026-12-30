#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace scene {
// size about 0x8 (never allocated alone)
struct IMesh : glitch::IReferenceCounted {
    IMesh() : glitch::IReferenceCounted(0) {} // only inlined in the original
    HEADER_IMPLICIT(virtual ~IMesh();) // slot +0x00 0x3637f8
    virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const = 0; // slot +0x0C
    virtual unsigned int getMeshBufferCount() const = 0; // slot +0x10
    virtual boost::intrusive_ptr<glitch::scene::CMeshBuffer> getMeshBuffer(unsigned int) const = 0; // slot +0x14
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const = 0; // slot +0x18
    virtual boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> getMaterialVertexAttributeMap(unsigned int) const = 0; // slot +0x1C
    virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &) = 0; // slot +0x20
    virtual const glitch::core::aabbox3df &getBoundingBox() const = 0; // slot +0x24
    virtual void setBoundingBox(const glitch::core::aabbox3df &) = 0; // slot +0x28
    virtual bool getUserProperty() const; // slot +0x2C 0x3637da
};
}}
SIZE_IS(glitch::scene::IMesh, 0x8); // estimated
