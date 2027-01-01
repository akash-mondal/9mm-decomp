#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/detail/IColladaSkinTechnique.h"

namespace glitch { namespace collada { namespace detail {
// size 0x30
struct CColladaHardwareTextureSkinTechnique : glitch::collada::detail::IColladaSkinTechnique {
    struct SHardwareData;
    // size not seen
    struct SHardwareData {
        unsigned short m_unk_0; // the parameter of the texture
        unsigned short m_unk_2; // the parameter of the size of a texel
        unsigned short m_unk_4; // the parameter of the weight count
        unsigned char m_unk_6;
        SHardwareData() : m_unk_0(0xffff), m_unk_2(0xffff), m_unk_4(0xffff), m_unk_6(0xff) {}
    };
    HEADER_INLINE virtual ~CColladaHardwareTextureSkinTechnique() HEADER_EMPTY_BODY // slot +0x00 0x3a4862
    virtual glitch::core::aabbox3df computeBoundingBox(); // slot +0x08 0x3a3d30
    virtual bool needOutputBuffer() const; // slot +0x0C 0x3a391a
    virtual void prepareCache(); // slot +0x10 0x3a3e82
    virtual bool init(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *, glitch::video::IVideoDriver *, bool); // slot +0x14 0x3a3a92
    virtual void skin(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *); // slot +0x18 0x3a3b26
    virtual bool checkAvailability(const glitch::video::STechnique &) const; // slot +0x1C 0x3a3ae4
    virtual void attach(glitch::scene::ISceneNode *); // slot +0x20 0x3a3922
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *); // slot +0x24 0x3a3930

    CColladaHardwareTextureSkinTechnique(glitch::collada::SSkin &, glitch::collada::SSkinCache &); // 0x3a418a
    static bool checkAvailabilityStatic(const glitch::video::STechnique &); // 0x3a3960
    void preparePtrCache(); // 0x3a39fc

    glitch::collada::SSkin *m_skin; // +0x4
    glitch::collada::SSkinCache *m_skinCache; // +0x8
    glitch::scene::ISceneNode *m_sceneNode; // +0xC
    glitch::video::IVideoDriver *m_videoDriver; // +0x10
    float m_unk_14; // +0x14
    std::map<unsigned int, glitch::collada::detail::CColladaHardwareTextureSkinTechnique::SHardwareData> m_unk_18; // +0x18
};
}}}
SIZE_IS(glitch::collada::detail::CColladaHardwareTextureSkinTechnique, 0x30);
AT(glitch::collada::detail::CColladaHardwareTextureSkinTechnique, m_videoDriver, 0x10);
AT(glitch::collada::detail::CColladaHardwareTextureSkinTechnique, m_unk_18, 0x18);
