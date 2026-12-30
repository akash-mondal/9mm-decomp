#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size 0x28
struct CSceneNodeAnimatorRotation : glitch::scene::ISceneNodeAnimator {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x35a14e
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x35a198
    virtual ~CSceneNodeAnimatorRotation(); // slot +0x08 0x35a3d6
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x35a288
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x35a24a
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x35a412

    CSceneNodeAnimatorRotation(unsigned int, const glitch::core::quaternion &); // 0x35a1e0

    glitch::core::quaternion m_rotation; // +0xC
    unsigned int m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorRotation, 0x28);
AT(glitch::scene::CSceneNodeAnimatorRotation, m_rotation, 0xC);
AT(glitch::scene::CSceneNodeAnimatorRotation, m_unk_1C, 0x1C);
