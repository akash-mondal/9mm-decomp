#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size 0x2C
struct CSceneNodeAnimatorFollowSpline : glitch::scene::ISceneNodeAnimator {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x359d04
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x359e46
    HEADER_INLINE virtual ~CSceneNodeAnimatorFollowSpline(); // slot +0x08 0x35a066
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x359a3a
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x3599ee
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x359ff0

    CSceneNodeAnimatorFollowSpline(unsigned int, const std::vector<glitch::core::vector3df, glitch::core::SAllocator<glitch::core::vector3df> > &, float = 1.0f, float = 0.5f); // 0x359988
    int clamp(int idx, int size); // only inlined in the original

    std::vector<glitch::core::vector3df, glitch::core::SAllocator<glitch::core::vector3df> > m_unk_C; // +0xC
    float m_speed; // +0x18
    float m_tightness; // +0x1C
    unsigned int m_unk_20; // +0x20
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorFollowSpline, 0x2C);
AT(glitch::scene::CSceneNodeAnimatorFollowSpline, m_unk_C, 0xC);
AT(glitch::scene::CSceneNodeAnimatorFollowSpline, m_unk_20, 0x20);
