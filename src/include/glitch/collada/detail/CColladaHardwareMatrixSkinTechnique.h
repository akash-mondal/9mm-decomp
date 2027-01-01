#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/detail/IColladaSkinTechnique.h"

namespace glitch { namespace collada { namespace detail {
// size 0x28
struct CColladaHardwareMatrixSkinTechnique : glitch::collada::detail::IColladaSkinTechnique {
    struct SHardwareData;
    // size not seen
    struct SHardwareData {
        unsigned short m_unk_0; // the parameter of the matrices
        unsigned short m_unk_2; // the parameter of the weight count
        SHardwareData() : m_unk_0(0xffff), m_unk_2(0xffff) {}
    };
    HEADER_INLINE virtual ~CColladaHardwareMatrixSkinTechnique() HEADER_EMPTY_BODY // slot +0x00 0x3a14fc
    virtual glitch::core::aabbox3df computeBoundingBox(); // slot +0x08 0x3a1050
    virtual bool needOutputBuffer() const; // slot +0x0C 0x3a0d02
    virtual void prepareCache(); // slot +0x10 0x3a11e2
    virtual bool init(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *, glitch::video::IVideoDriver *, bool); // slot +0x14 0x3a0e8e
    virtual void skin(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *); // slot +0x18 0x3a0ede
    virtual bool checkAvailability(const glitch::video::STechnique &) const; // slot +0x1C 0x3a0db6
    virtual void attach(glitch::scene::ISceneNode *); // slot +0x20 0x3a0d0a
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *); // slot +0x24 0x3a0d18

    CColladaHardwareMatrixSkinTechnique(glitch::collada::SSkin &, glitch::collada::SSkinCache &); // 0x3a11a2
    static bool checkAvailabilityStatic(const glitch::video::STechnique &); // 0x3a0d48
    void preparePtrCache(); // 0x3a0df8

    glitch::collada::SSkin *m_skin; // +0x4
    glitch::collada::SSkinCache *m_skinCache; // +0x8
    glitch::scene::ISceneNode *m_sceneNode; // +0xC
    std::map<unsigned short, glitch::collada::detail::CColladaHardwareMatrixSkinTechnique::SHardwareData, std::less<unsigned short>, glitch::core::SAllocator<std::pair<const unsigned short, glitch::collada::detail::CColladaHardwareMatrixSkinTechnique::SHardwareData> > > m_unk_10; // +0x10
};
}}}
SIZE_IS(glitch::collada::detail::CColladaHardwareMatrixSkinTechnique, 0x28);
AT(glitch::collada::detail::CColladaHardwareMatrixSkinTechnique, m_unk_10, 0x10);
