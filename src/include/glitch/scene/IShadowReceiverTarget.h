#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace scene {
// size about 0x20 (never allocated alone)
struct IShadowReceiverTarget : glitch::IReferenceCounted {
    virtual int getPassCount() const = 0; // slot +0x0C, names of the five functions unknown
    virtual void setupPass(int) = 0; // slot +0x10
    virtual void begin(glitch::video::IVideoDriver *) = 0; // slot +0x14
    virtual void beginPass(glitch::video::IVideoDriver *) = 0; // slot +0x18
    virtual void endPass(glitch::video::IVideoDriver *) = 0; // slot +0x1C

    char pad_8[12]; // +0x8
    glitch::scene::CCameraSceneNode *m_cameraSceneNode; // +0x14
    char pad_18[4]; // +0x18
    glitch::video::SColor m_color; // +0x1C
};
}}
SIZE_IS(glitch::scene::IShadowReceiverTarget, 0x20); // estimated
AT(glitch::scene::IShadowReceiverTarget, m_color, 0x1C);
