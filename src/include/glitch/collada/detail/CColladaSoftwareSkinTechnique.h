#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/detail/IColladaSkinTechnique.h"

namespace glitch { namespace collada { namespace detail {
// size 0x2C
struct CColladaSoftwareSkinTechnique : glitch::collada::detail::IColladaSkinTechnique {
    struct SSoftwareColorGenData;
    // size not seen
    struct SSoftwareColorGenData {
        int m_unk_0; // size not seen
    };
    HEADER_INLINE virtual ~CColladaSoftwareSkinTechnique() HEADER_EMPTY_BODY // slot +0x00 0x3a2642
    virtual glitch::core::aabbox3df computeBoundingBox(); // slot +0x08 0x3a19ec
    virtual bool needOutputBuffer() const; // slot +0x0C 0x3a1882
    virtual void prepareCache(); // slot +0x10 0x3a24b0
    virtual bool init(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *, glitch::video::IVideoDriver *, bool); // slot +0x14 0x3a1b3e
    virtual void skin(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *); // slot +0x18 0x3a1d64
    virtual bool checkAvailability(const glitch::video::STechnique &) const; // slot +0x1C 0x3a188c
    virtual void attach(glitch::scene::ISceneNode *); // slot +0x20 0x3a1896
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *); // slot +0x24 0x3a193a

    CColladaSoftwareSkinTechnique(glitch::collada::SSkin &, glitch::collada::SSkinCache &); // 0x3a246c
    void preparePtrCache(); // 0x3a18a4

    glitch::collada::SSkin *m_skin; // +0x4
    glitch::collada::SSkinCache *m_skinCache; // +0x8
    glitch::scene::ISceneNode *m_sceneNode; // +0xC
    bool m_unk_10; // +0x10
    std::map<unsigned int, glitch::collada::detail::CColladaSoftwareSkinTechnique::SSoftwareColorGenData, std::less<unsigned int>, glitch::core::SAllocator<std::pair<const unsigned int, glitch::collada::detail::CColladaSoftwareSkinTechnique::SSoftwareColorGenData> > > m_unk_14; // +0x14
};
}}}
SIZE_IS(glitch::collada::detail::CColladaSoftwareSkinTechnique, 0x2C);
AT(glitch::collada::detail::CColladaSoftwareSkinTechnique, m_unk_10, 0x10);
AT(glitch::collada::detail::CColladaSoftwareSkinTechnique, m_unk_14, 0x14);
