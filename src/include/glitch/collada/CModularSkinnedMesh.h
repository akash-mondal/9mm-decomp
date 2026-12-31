#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/ISkinnedMesh.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace collada {
// size 0x5C
struct CModularSkinnedMesh : glitch::collada::ISkinnedMesh {
    struct SModularBuffer;
    struct SModule;
    // size about 0x20 (never allocated alone)
    struct SModularBuffer {
        SModularBuffer(); // only inlined in the original
        HEADER_IMPLICIT(~SModularBuffer();) // 0x2da1aa
        HEADER_IMPLICIT(HEADER_INLINE SModularBuffer(const glitch::collada::CModularSkinnedMesh::SModularBuffer &);) // 0x2db5ca
        int reallocate(unsigned int, unsigned int, bool); // 0x2da0e2
        HEADER_IMPLICIT(HEADER_INLINE glitch::collada::CModularSkinnedMesh::SModularBuffer &operator=(const glitch::collada::CModularSkinnedMesh::SModularBuffer &);) // 0x2dbbd8

        boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_referenceCounted; // +0x0
        boost::intrusive_ptr<glitch::video::CMaterial> m_unk_4; // +0x4
        boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_8; // +0x8
        std::vector<unsigned int, glitch::core::SAllocator<unsigned int> > m_unk_C; // +0xC
        boost::intrusive_ptr<glitch::video::IBuffer> m_unk_18; // +0x18
        bool m_unk_1C; // +0x1C, the modules share this buffer
    };
    // size about 0x8 (never allocated alone)
    struct SModule {
        SModule() : m_unk_0(-1) {} // only inlined in the original

        int m_unk_0; // +0x0
        boost::intrusive_ptr<glitch::collada::ISkinnedMesh> m_referenceCounted; // +0x4
    };
    virtual ~CModularSkinnedMesh(); // slot +0x00 0x2da242
    virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const; // slot +0x0C 0x2d9cea
    virtual unsigned int getMeshBufferCount() const; // slot +0x10 0x2d9d18
    virtual boost::intrusive_ptr<glitch::scene::CMeshBuffer> getMeshBuffer(unsigned int) const; // slot +0x14 0x2d9e7a
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x18 0x2d9d4e
    virtual boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> getMaterialVertexAttributeMap(unsigned int) const; // slot +0x1C 0x2d9d2a
    virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // slot +0x20 0x2d9f80
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x2d9cc8
    virtual int getType() const; // slot +0x30 0x2d9c28
    virtual void onAnimate(unsigned int); // slot +0x34 0x2d9ed0
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, unsigned int); // slot +0x38 0x2d9ff2
    virtual void updateTechnique(unsigned int); // slot +0x48 0x2d9d98
    virtual void skin(unsigned int); // slot +0x4C 0x2da280
    virtual bool needOutputBuffer() const; // slot +0x50 0x2d9c32
    virtual void setIsSkinningEnabled(bool); // slot +0x54 0x2d9de2

    CModularSkinnedMesh(const glitch::collada::CColladaDatabase &, glitch::collada::SInstanceModularSkin *, glitch::collada::CRootSceneNode *, int, bool, glitch::video::IVideoDriver *); // 0x2db18e
    bool isOutputBufferInUse() const { return m_unk_14 & 1; } // only inlined in the original
    int getCurrentModuleId(int) const; // 0x2d9c16
    void computeBoundingBox(); // 0x2d9c3e
    const char *getCategoryName(int) const; // 0x2d9cfa
    int getCategoryModuleCount(int) const; // 0x2d9d72
    int getCategoryCount() const; // 0x2d9d8a
    const char *getModuleName(int, int) const; // 0x2d9e48
    int getModuleId(const char *) const; // 0x2d9f10
    int updateBuffer(bool); // 0x2da56c
    int setModuleCount(unsigned int, bool); // 0x2daf88
    void setCategoryModule(int, int, bool); // 0x2db08e

    glitch::collada::SInstanceModularSkin *m_instanceModularSkin; // +0x1C
    glitch::collada::CRootSceneNode *m_unk_20; // +0x20
    std::vector<glitch::collada::CModularSkinnedMesh::SModule, glitch::core::SAllocator<glitch::collada::CModularSkinnedMesh::SModule> > m_unk_24; // +0x24
    std::vector<glitch::collada::CModularSkinnedMesh::SModularBuffer, glitch::core::SAllocator<glitch::collada::CModularSkinnedMesh::SModularBuffer> > m_unk_30; // +0x30
    int m_unk_3C; // +0x3C
    glitch::core::aabbox3df m_unk_40; // +0x40
    bool m_unk_58; // +0x58
    bool m_unk_59; // +0x59
};
}}
SIZE_IS(glitch::collada::CModularSkinnedMesh, 0x5C);
AT(glitch::collada::CModularSkinnedMesh, m_unk_24, 0x24);
AT(glitch::collada::CModularSkinnedMesh, m_unk_40, 0x40);
AT(glitch::collada::CModularSkinnedMesh, m_unk_59, 0x59);
SIZE_IS(glitch::collada::CModularSkinnedMesh::SModularBuffer, 0x20); // estimated
AT(glitch::collada::CModularSkinnedMesh::SModularBuffer, m_referenceCounted, 0x0);
AT(glitch::collada::CModularSkinnedMesh::SModularBuffer, m_unk_C, 0xC);
AT(glitch::collada::CModularSkinnedMesh::SModularBuffer, m_unk_1C, 0x1C);
SIZE_IS(glitch::collada::CModularSkinnedMesh::SModule, 0x8); // estimated
AT(glitch::collada::CModularSkinnedMesh::SModule, m_unk_0, 0x0);
AT(glitch::collada::CModularSkinnedMesh::SModule, m_referenceCounted, 0x4);
