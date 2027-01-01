#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/detail/IColladaSkinTechnique.h"

namespace glitch { namespace collada { namespace detail {
// size 0x28
struct CColladaHardwareQuatSkinTechnique : glitch::collada::detail::IColladaSkinTechnique {
    struct SHardwareData;
    // size not seen
    struct SHardwareData {
        unsigned short m_unk_0[2]; // the parameters of the real and the dual parts
        unsigned short m_unk_4; // the parameter of the weight count
        unsigned char m_unk_6;
        SHardwareData() : m_unk_4(0xffff), m_unk_6(0xff) { m_unk_0[0] = 0xffff; m_unk_0[1] = 0xffff; }
    };
    HEADER_INLINE virtual ~CColladaHardwareQuatSkinTechnique() HEADER_EMPTY_BODY // slot +0x00 0x3a38a8
    virtual glitch::core::aabbox3df computeBoundingBox(); // slot +0x08 0x3a3014
    virtual bool needOutputBuffer() const; // slot +0x0C 0x3a2a72
    virtual void prepareCache(); // slot +0x10 0x3a2c94
    virtual bool init(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *, glitch::video::IVideoDriver *, bool); // slot +0x14 0x3a2c44
    virtual void skin(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *); // slot +0x18 0x3a2dba
    virtual bool checkAvailability(const glitch::video::STechnique &) const; // slot +0x1C 0x3a2b6c
    virtual void attach(glitch::scene::ISceneNode *); // slot +0x20 0x3a2a7a
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *); // slot +0x24 0x3a2a88

    CColladaHardwareQuatSkinTechnique(glitch::collada::SSkin &, glitch::collada::SSkinCache &); // 0x3a3166
    static bool checkAvailabilityStatic(const glitch::video::STechnique &); // 0x3a2ab8
    void preparePtrCache(); // 0x3a2bae

    glitch::collada::SSkin *m_skin; // +0x4
    glitch::collada::SSkinCache *m_skinCache; // +0x8
    glitch::scene::ISceneNode *m_sceneNode; // +0xC
    std::map<unsigned int, glitch::collada::detail::CColladaHardwareQuatSkinTechnique::SHardwareData> m_unk_10; // +0x10
};
}}}
SIZE_IS(glitch::collada::detail::CColladaHardwareQuatSkinTechnique, 0x28);
AT(glitch::collada::detail::CColladaHardwareQuatSkinTechnique, m_unk_10, 0x10);
