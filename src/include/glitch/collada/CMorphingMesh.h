#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/IMesh.h"
#include "glitch/collada/SController.h"

namespace glitch { namespace collada {
// size 0x40
struct CMorphingMesh : glitch::collada::IMesh {
    struct SBuffer;
    struct STarget;
    // size about 0xC (never allocated alone)
    struct SBuffer {
        SBuffer(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &meshBuffer = 0, const boost::intrusive_ptr<glitch::video::CMaterial> &material = 0, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &attributeMap = 0) // only inlined in the original
            : m_referenceCounted(meshBuffer), m_unk_4(material), m_unk_8(attributeMap) {}
        HEADER_IMPLICIT(HEADER_INLINE ~SBuffer();) // 0x2dd9aa
        HEADER_INLINE glitch::collada::CMorphingMesh::SBuffer &operator=(const glitch::collada::CMorphingMesh::SBuffer &); // 0x2dda1e

        boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_referenceCounted; // +0x0
        boost::intrusive_ptr<glitch::video::CMaterial> m_unk_4; // +0x4
        boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_8; // +0x8
    };
    // size about 0x8 (never allocated alone)
    struct STarget {
        STarget(const boost::intrusive_ptr<glitch::collada::IMesh> &mesh, float weight) : m_referenceCounted(mesh), m_unk_4(weight) {} // only inlined in the original

        boost::intrusive_ptr<glitch::collada::IMesh> m_referenceCounted; // +0x0
        float m_unk_4; // +0x4
    };
    virtual ~CMorphingMesh(); // slot +0x00 0x2dc6ba
    virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const; // slot +0x0C 0x2dc50c
    virtual unsigned int getMeshBufferCount() const; // slot +0x10 0x2dc532
    virtual boost::intrusive_ptr<glitch::scene::CMeshBuffer> getMeshBuffer(unsigned int) const; // slot +0x14 0x2dc590
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x18 0x2dc56c
    virtual boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> getMaterialVertexAttributeMap(unsigned int) const; // slot +0x1C 0x2dc548
    virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // slot +0x20 0x2dc5b4
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x2dc51c
    virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0x28 0x2dc506
    virtual int getType() const; // slot +0x30 0x2dc4fc
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, unsigned int); // slot +0x38 0x2dd172
    virtual void releaseProcessBuffer(glitch::video::IVideoDriver *, unsigned int); // slot +0x3C 0x2dd324
    virtual void init(glitch::video::IVideoDriver *, bool); // slot +0x40 0x2dca3a

    CMorphingMesh(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SController &, glitch::collada::CRootSceneNode *); // 0x2dc976
    void instanciateMesh(glitch::video::IVideoDriver *, glitch::collada::CRootSceneNode *); // 0x2dc72c
    void morph(unsigned int); // 0x2dccd0

    std::vector<glitch::collada::CMorphingMesh::SBuffer, glitch::core::SAllocator<glitch::collada::CMorphingMesh::SBuffer> > m_unk_18; // +0x18
    std::vector<glitch::collada::CMorphingMesh::STarget, glitch::core::SAllocator<glitch::collada::CMorphingMesh::STarget> > m_unk_24; // +0x24
    const glitch::collada::SController::SMorph *m_unk_30; // +0x30
    char pad_34[4]; // +0x34
    glitch::collada::CRootSceneNode *m_rootSceneNode; // +0x38
    int m_unk_3C; // +0x3C
};
}}
SIZE_IS(glitch::collada::CMorphingMesh, 0x40);
AT(glitch::collada::CMorphingMesh, m_unk_18, 0x18);
AT(glitch::collada::CMorphingMesh, m_unk_30, 0x30);
AT(glitch::collada::CMorphingMesh, m_unk_3C, 0x3C);
SIZE_IS(glitch::collada::CMorphingMesh::SBuffer, 0xC); // estimated
AT(glitch::collada::CMorphingMesh::SBuffer, m_referenceCounted, 0x0);
AT(glitch::collada::CMorphingMesh::SBuffer, m_unk_8, 0x8);
SIZE_IS(glitch::collada::CMorphingMesh::STarget, 0x8); // estimated
AT(glitch::collada::CMorphingMesh::STarget, m_referenceCounted, 0x0);
AT(glitch::collada::CMorphingMesh::STarget, m_unk_4, 0x4);
