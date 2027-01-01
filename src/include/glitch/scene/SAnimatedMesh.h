#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IAnimatedMesh.h"

namespace glitch { namespace scene {
// size 0x30
struct SAnimatedMesh : glitch::scene::IAnimatedMesh {
    HEADER_INLINE virtual ~SAnimatedMesh(); // slot +0x00 0x341ea0
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const; // slot +0x0C 0x3422ac
    HEADER_INLINE virtual unsigned int getMeshBufferCount() const; // slot +0x10 0x341576
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::scene::CMeshBuffer> getMeshBuffer(unsigned int) const; // slot +0x14 0x341538
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x18 0x34163a
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> getMaterialVertexAttributeMap(unsigned int) const; // slot +0x1C 0x3415fc
    HEADER_INLINE virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // slot +0x20 0x3415c6
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x341402
    HEADER_INLINE virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0x28 0x34140e
    HEADER_INLINE virtual unsigned int getFrameCount() const; // slot +0x30 0x341448
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::scene::IMesh> getMesh(int, int, int = -1, int = -1); // slot +0x34 0x341596
    HEADER_INLINE virtual glitch::scene::E_ANIMATED_MESH_TYPE getMeshType() const; // slot +0x38 0x34143c

    HEADER_INLINE SAnimatedMesh(const boost::intrusive_ptr<glitch::scene::IMesh> & = 0, glitch::scene::E_ANIMATED_MESH_TYPE = scene::EAMT_0); // 0x342238
    HEADER_INLINE void recalculateBoundingBox(); // 0x34145a

    glitch::core::aabbox3df m_boundingBox; // +0x8
    std::vector<boost::intrusive_ptr<glitch::scene::IMesh>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::scene::IMesh> > > m_unk_20; // +0x20
    glitch::scene::E_ANIMATED_MESH_TYPE m_meshType; // +0x2C
};
}}
SIZE_IS(glitch::scene::SAnimatedMesh, 0x30);
AT(glitch::scene::SAnimatedMesh, m_unk_20, 0x20);
AT(glitch::scene::SAnimatedMesh, m_meshType, 0x2C);
