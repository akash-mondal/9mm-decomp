#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/IMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/core/aabbox3d.h"

namespace glitch { namespace collada {
// size 0x3C
struct CMesh : glitch::collada::IMesh {
    struct SBuffer;
    // size about 0xC (never allocated alone)
    struct SBuffer {
        HEADER_IMPLICIT(HEADER_INLINE ~SBuffer();) // 0x2d8f54
        HEADER_IMPLICIT(HEADER_INLINE glitch::collada::CMesh::SBuffer &operator=(const glitch::collada::CMesh::SBuffer &);) // 0x2d91b8
        SBuffer(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &meshBuffer, const boost::intrusive_ptr<glitch::video::CMaterial> &material = 0,
            const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &attributeMap = 0) // only inlined in the original
            : m_referenceCounted(meshBuffer), m_unk_4(material), m_unk_8(attributeMap) {}

        boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_referenceCounted; // +0x0
        boost::intrusive_ptr<glitch::video::CMaterial> m_unk_4; // +0x4
        boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_8; // +0x8
    };
    virtual ~CMesh(); // slot +0x00 0x2d8ad6
    virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const; // slot +0x0C 0x2d8f12
    virtual unsigned int getMeshBufferCount() const; // slot +0x10 0x2d8b48
    virtual boost::intrusive_ptr<glitch::scene::CMeshBuffer> getMeshBuffer(unsigned int) const; // slot +0x14 0x2d8b08
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x18 0x2d8a66
    virtual boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> getMaterialVertexAttributeMap(unsigned int) const; // slot +0x1C 0x2d8b60
    virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // slot +0x20 0x2d8c2c
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x2d8a2c
    virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0x28 0x2d8a38
    virtual int getType() const; // slot +0x30 0x2d8a24

    CMesh(const glitch::collada::CMesh &); // 0x2d8ba0
    CMesh(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, const glitch::collada::SGeometry &, const glitch::collada::SBufferConfig &, const glitch::collada::SBufferConfig &, bool); // 0x2d8cac

    std::vector<glitch::collada::CMesh::SBuffer, glitch::core::SAllocator<glitch::collada::CMesh::SBuffer> > m_unk_18; // +0x18
    glitch::core::aabbox3df m_boundingBox; // +0x24
};
}}
SIZE_IS(glitch::collada::CMesh, 0x3C);
AT(glitch::collada::CMesh, m_unk_18, 0x18);
AT(glitch::collada::CMesh, m_boundingBox, 0x24);
SIZE_IS(glitch::collada::CMesh::SBuffer, 0xC); // estimated
AT(glitch::collada::CMesh::SBuffer, m_referenceCounted, 0x0);
AT(glitch::collada::CMesh::SBuffer, m_unk_8, 0x8);
