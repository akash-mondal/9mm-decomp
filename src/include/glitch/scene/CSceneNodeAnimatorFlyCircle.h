#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size 0x50
struct CSceneNodeAnimatorFlyCircle : glitch::scene::ISceneNodeAnimator {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x358e5c
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x359174
    HEADER_INLINE virtual ~CSceneNodeAnimatorFlyCircle(); // slot +0x08 0x359412
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x359290
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x359122
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x35938e

    CSceneNodeAnimatorFlyCircle(unsigned int, const glitch::core::vector3df &, float, float, const glitch::core::vector3df &); // 0x35905c
    void init(); // 0x358ef4

    glitch::core::vector3df m_unk_C; // +0xC
    glitch::core::vector3df m_unk_18; // +0x18
    glitch::core::vector3df m_unk_24; // +0x24
    glitch::core::vector3df m_unk_30; // +0x30
    float m_radius; // +0x3C
    float m_speed; // +0x40
    unsigned int m_unk_44; // +0x44
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorFlyCircle, 0x50);
AT(glitch::scene::CSceneNodeAnimatorFlyCircle, m_unk_C, 0xC);
AT(glitch::scene::CSceneNodeAnimatorFlyCircle, m_unk_30, 0x30);
AT(glitch::scene::CSceneNodeAnimatorFlyCircle, m_unk_44, 0x44);
