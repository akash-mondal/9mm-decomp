#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/SSkinBuffer.h"
#include "glitch/collada/ISkinnedMesh.h"
#include "glitch/collada/SSkinBuffer.h"
#include "glitch/collada/SSkinCache.h"
#include "glitch/collada/detail/IColladaSkinTechnique.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"

namespace glitch { namespace collada {
// size 0x8C
struct CSkinnedMesh : glitch::collada::ISkinnedMesh {
    virtual ~CSkinnedMesh(); // slot +0x00 0x2ef44a
    virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const; // slot +0x0C 0x2eeafc
    virtual unsigned int getMeshBufferCount() const; // slot +0x10 0x2eec58
    virtual boost::intrusive_ptr<glitch::scene::CMeshBuffer> getMeshBuffer(unsigned int) const; // slot +0x14 0x2eeb60
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x18 0x2eee04
    virtual boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> getMaterialVertexAttributeMap(unsigned int) const; // slot +0x1C 0x2eede0
    virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // slot +0x20 0x2eee28
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x2eeada
    virtual int getType() const; // slot +0x30 0x2eea88
    virtual void onAnimate(unsigned int); // slot +0x34 0x2eec6c
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, unsigned int); // slot +0x38 0x2eefa4
    virtual void releaseProcessBuffer(glitch::video::IVideoDriver *, unsigned int); // slot +0x3C 0x2eec96
    virtual void init(glitch::video::IVideoDriver *, bool); // slot +0x40 0x2ef2c2
    virtual void setTransform(glitch::video::IVideoDriver *, const glitch::core::matrix4 &); // slot +0x44 0x2eeece
    virtual void updateTechnique(unsigned int); // slot +0x48 0x2eecf4
    virtual void skin(unsigned int); // slot +0x4C 0x2ef80c
    virtual bool needOutputBuffer() const; // slot +0x50 0x2eec08
    virtual void setIsSkinningEnabled(bool); // slot +0x54 0x2ef152
    virtual glitch::core::matrix4 getTransform(const glitch::core::matrix4 &) const; // slot +0x58 0x2eef4a

    CSkinnedMesh(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SController &, glitch::collada::CRootSceneNode *); // 0x2ef5fc
    void computeBoundingBox(); // 0x2eea92
    void attach(glitch::scene::ISceneNode *); // 0x2eeb0c
    void reverifySkinTechnique(const glitch::collada::SSkinBuffer &) const; // 0x2eeb94
    void instanciateMesh(glitch::video::IVideoDriver *, glitch::collada::CRootSceneNode *); // 0x2ef4b4

    glitch::collada::SSkin *m_skin; // +0x1C
    bool m_unk_20; // +0x20, the buffers never change
    char pad_21[1]; // +0x21
    bool m_unk_22; // +0x22
    bool m_unk_23; // +0x23, a process buffer of the mesh is in use
    glitch::core::aabbox3df m_unk_24; // +0x24
    boost::scoped_ptr<glitch::collada::detail::IColladaSkinTechnique> m_unk_3C[4]; // +0x3C, the best one first
    std::vector<glitch::collada::SSkinBuffer, glitch::core::SAllocator<glitch::collada::SSkinBuffer> > m_unk_4C; // +0x4C
    boost::intrusive_ptr<glitch::collada::IMesh> m_mesh; // +0x58
    glitch::scene::ISceneNode *m_node; // +0x5C
    glitch::collada::SSkinCache m_skinCache; // +0x60
};
}}
SIZE_IS(glitch::collada::CSkinnedMesh, 0x8C);
AT(glitch::collada::CSkinnedMesh, m_unk_24, 0x24);
AT(glitch::collada::CSkinnedMesh, m_unk_3C, 0x3C);
