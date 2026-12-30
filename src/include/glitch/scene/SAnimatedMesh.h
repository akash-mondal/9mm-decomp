#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IAnimatedMesh.h"

namespace glitch { namespace scene {
// size 0x30
struct SAnimatedMesh : glitch::scene::IAnimatedMesh {
    virtual ~SAnimatedMesh(); // slot +0x00 0x341ea0
    virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const; // slot +0x0C 0x3422ac
    virtual unsigned int getMeshBufferCount() const; // slot +0x10 0x341576
    virtual boost::intrusive_ptr<glitch::IReferenceCounted> getMeshBuffer(unsigned int) const; // slot +0x14 0x341538
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x18 0x34163a
    virtual boost::intrusive_ptr<glitch::ISharedMemoryBlockHeader<glitch::video::CMaterialVertexAttributeMap> > getMaterialVertexAttributeMap(unsigned int) const; // slot +0x1C 0x3415fc
    virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // slot +0x20 0x3415c6
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x341402
    virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0x28 0x34140e
    virtual unsigned int getFrameCount() const; // slot +0x30 0x341448
    virtual boost::intrusive_ptr<glitch::scene::IMesh> getMesh(int, int, int, int); // slot +0x34 0x341596
    virtual glitch::scene::E_ANIMATED_MESH_TYPE getMeshType() const; // slot +0x38 0x34143c

    SAnimatedMesh(const boost::intrusive_ptr<glitch::scene::IMesh> &, glitch::scene::E_ANIMATED_MESH_TYPE); // 0x342238
    void recalculateBoundingBox(); // 0x34145a

    std::vector<boost::intrusive_ptr<glitch::scene::IMesh>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::scene::IMesh> > > m_unk_20; // +0x20
    glitch::scene::E_ANIMATED_MESH_TYPE m_meshType; // +0x2C
};
}}
SIZE_IS(glitch::scene::SAnimatedMesh, 0x30);
AT(glitch::scene::SAnimatedMesh, m_unk_20, 0x20);
AT(glitch::scene::SAnimatedMesh, m_meshType, 0x2C);
