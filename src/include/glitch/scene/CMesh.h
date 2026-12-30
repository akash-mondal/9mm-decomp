#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/IMesh.h"

namespace glitch { namespace scene {
// size 0x2C
struct CMesh : glitch::scene::IMesh {
    struct SBuffer;
    // size about 0xC (never allocated alone)
    struct SBuffer {
        ~SBuffer(); // 0x3400e4
        glitch::scene::CMesh::SBuffer &operator=(const glitch::scene::CMesh::SBuffer &); // 0x3401d8

        glitch::IReferenceCounted *m_referenceCounted; // +0x0
        glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> *m_unk_4; // +0x4
        glitch::ISharedMemoryBlockHeader<glitch::video::CMaterialVertexAttributeMap> *m_unk_8; // +0x8
    };
    virtual ~CMesh(); // slot +0x00 0x33fd46
    virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const; // slot +0x0C 0x34003a
    virtual int getMeshBufferCount() const; // slot +0x10 0x33fdbc
    virtual boost::intrusive_ptr<glitch::IReferenceCounted> getMeshBuffer(unsigned int) const; // slot +0x14 0x33fd7c
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x18 0x33fd06
    virtual boost::intrusive_ptr<glitch::ISharedMemoryBlockHeader<glitch::video::CMaterialVertexAttributeMap> > getMaterialVertexAttributeMap(unsigned int) const; // slot +0x1C 0x33fdd4
    virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // slot +0x20 0x33ff64
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x33fcfa
    virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0x28 0x33ff04

    CMesh(); // 0x33fcb4
    void recalculateBoundingBox(); // 0x33fe14
    void addMeshBuffer(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // 0x33ffe4

    std::vector<glitch::scene::CMesh::SBuffer, glitch::core::SAllocator<glitch::scene::CMesh::SBuffer> > m_unk_8; // +0x8
    glitch::core::aabbox3df m_boundingBox; // +0x14
};
}}
SIZE_IS(glitch::scene::CMesh, 0x2C);
AT(glitch::scene::CMesh, m_unk_8, 0x8);
AT(glitch::scene::CMesh, m_boundingBox, 0x14);
SIZE_IS(glitch::scene::CMesh::SBuffer, 0xC); // estimated
AT(glitch::scene::CMesh::SBuffer, m_referenceCounted, 0x0);
AT(glitch::scene::CMesh::SBuffer, m_unk_8, 0x8);
