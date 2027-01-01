#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada { namespace detail {
// size about 0x4 (never allocated alone)
struct IColladaSkinTechnique {
    virtual ~IColladaSkinTechnique(); // slot +0x00 0x3a26d8
    virtual glitch::core::aabbox3df computeBoundingBox() = 0; // slot +0x08
    virtual bool needOutputBuffer() const = 0; // slot +0x0C
    virtual void prepareCache() = 0; // slot +0x10
    virtual bool init(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *, glitch::video::IVideoDriver *, bool) = 0; // slot +0x14
    virtual void skin(glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *) = 0; // slot +0x18
    virtual bool checkAvailability(const glitch::video::STechnique &) const = 0; // slot +0x1C
    virtual void attach(glitch::scene::ISceneNode *) = 0; // slot +0x20
    virtual int onPrepareBufferForRendering(glitch::collada::E_PREPARE_BUFFER_STEP, glitch::video::IVideoDriver *, glitch::collada::SSkinBuffer &, glitch::scene::CMeshBuffer *) = 0; // slot +0x24

    glitch::scene::CMeshBuffer *initProxyBuffer(glitch::scene::CMeshBuffer *, glitch::collada::SSkinBuffer &, glitch::collada::SSkin &, glitch::video::IVideoDriver *); // 0x3a26e6

};
}}}
SIZE_IS(glitch::collada::detail::IColladaSkinTechnique, 0x4); // estimated
