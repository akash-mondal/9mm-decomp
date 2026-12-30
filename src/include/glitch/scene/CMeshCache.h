#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/core/isLess.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace scene {
// size 0x18
struct CMeshCache : glitch::IReferenceCounted {
    struct MeshEntry;
    // size about 0x8 (never allocated alone)
    struct MeshEntry {
        HEADER_IMPLICIT(HEADER_INLINE ~MeshEntry();) // 0x341914
        HEADER_INLINE glitch::scene::CMeshCache::MeshEntry &operator=(const glitch::scene::CMeshCache::MeshEntry &); // 0x34185c

        bool operator<(const MeshEntry &other) const { return glitch::core::isLess(m_unk_0, other.m_unk_0); }

        glitch::core::stringc m_unk_0; // +0x0
        boost::intrusive_ptr<glitch::scene::IAnimatedMesh> m_referenceCounted; // +0x4
    };
    virtual ~CMeshCache(); // slot +0x00 0x34091c
    virtual void addMesh(const char *, const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &); // slot +0x0C 0x340b0a
    virtual void removeMesh(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &); // slot +0x10 0x34082a
    virtual void removeMesh(const boost::intrusive_ptr<const glitch::scene::IMesh> &); // slot +0x14 0x340db2
    virtual unsigned int getMeshCount() const; // slot +0x18 0x3406d2
    virtual int getMeshIndex(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &) const; // slot +0x1C 0x340740
    virtual int getMeshIndex(const boost::intrusive_ptr<const glitch::scene::IMesh> &) const; // slot +0x20 0x340d24
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> getMeshByIndex(unsigned int); // slot +0x24 0x340708
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> getMeshByFilename(const char *); // slot +0x28 0x34086e
    virtual const char *getMeshFilename(unsigned int) const; // slot +0x2C 0x3406e4
    virtual const char *getMeshFilename(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &) const; // slot +0x30 0x340774
    virtual const char *getMeshFilename(const boost::intrusive_ptr<const glitch::scene::IMesh> &) const; // slot +0x34 0x340c92
    virtual bool setMeshFilename(unsigned int, const char *); // slot +0x38 0x340a56
    virtual bool setMeshFilename(const boost::intrusive_ptr<const glitch::scene::IAnimatedMesh> &, const char *); // slot +0x3C 0x3409e0
    virtual bool setMeshFilename(const boost::intrusive_ptr<const glitch::scene::IMesh> &, const char *); // slot +0x40 0x340bb2
    virtual bool isMeshLoaded(const char *); // slot +0x44 0x3409a2
    virtual void clear(); // slot +0x48 0x34096c
    virtual void clearUnusedMeshes(); // slot +0x4C 0x3407dc
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> addHillPlaneMesh(unsigned int, const char *, const glitch::core::dimension2df &, const glitch::core::dimension2d<unsigned int> &, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &, float, const glitch::core::dimension2df &, const glitch::core::dimension2df &); // slot +0x50 0x341294
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> addTerrainMesh(const char *, const boost::intrusive_ptr<glitch::video::CImage> &, const boost::intrusive_ptr<glitch::video::CImage> &, const glitch::core::dimension2df &, float, const glitch::core::dimension2di &); // slot +0x54 0x34113a
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> addArrowMesh(unsigned int, const char *, glitch::video::SColor, glitch::video::SColor, unsigned int, unsigned int, float, float, float, float); // slot +0x58 0x340fc0
    virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> addSphereMesh(unsigned int, const char *, float, unsigned int, unsigned int); // slot +0x5C 0x340e76

    CMeshCache(glitch::video::IVideoDriver *); // 0x3407ac

    std::vector<glitch::scene::CMeshCache::MeshEntry, glitch::core::SAllocator<glitch::scene::CMeshCache::MeshEntry> > m_unk_8; // +0x8
    glitch::video::IVideoDriver *m_videoDriver; // +0x14
};
}}
SIZE_IS(glitch::scene::CMeshCache, 0x18);
AT(glitch::scene::CMeshCache, m_unk_8, 0x8);
AT(glitch::scene::CMeshCache, m_videoDriver, 0x14);
SIZE_IS(glitch::scene::CMeshCache::MeshEntry, 0x8); // estimated
AT(glitch::scene::CMeshCache::MeshEntry, m_unk_0, 0x0);
AT(glitch::scene::CMeshCache::MeshEntry, m_referenceCounted, 0x4);
