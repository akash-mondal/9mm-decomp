#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size 0x4C
struct CSceneNodeAnimatorFlyStraight : glitch::scene::ISceneNodeAnimator {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x359484
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x359710
    virtual ~CSceneNodeAnimatorFlyStraight(); // slot +0x08 0x35953c
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x3597b4
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x3596bc
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x359946

    CSceneNodeAnimatorFlyStraight(const glitch::core::vector3df &, const glitch::core::vector3df &, unsigned int, bool, unsigned int); // 0x359608
    void recalculateImidiateValues(); // 0x359578

    glitch::core::vector3df m_unk_C; // +0xC
    glitch::core::vector3df m_unk_18; // +0x18
    glitch::core::vector3df m_unk_24; // +0x24
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    unsigned int m_unk_38; // +0x38
    unsigned int m_timeForWay; // +0x3C
    bool m_loop; // +0x40
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorFlyStraight, 0x4C);
AT(glitch::scene::CSceneNodeAnimatorFlyStraight, m_unk_C, 0xC);
AT(glitch::scene::CSceneNodeAnimatorFlyStraight, m_unk_34, 0x34);
AT(glitch::scene::CSceneNodeAnimatorFlyStraight, m_loop, 0x40);
