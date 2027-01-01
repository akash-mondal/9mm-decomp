#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CContainerFilterNode.h"

// size 0xAC
struct CustomSceneNodeAnimatorMixer : CustomSceneNodeAnimatorBlender {
    HEADER_INLINE virtual ~CustomSceneNodeAnimatorMixer() HEADER_EMPTY_BODY // slot +0x08 0x11cad6
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x11c0a4
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x11b7f0
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x11b272
    virtual void compile(std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > *); // slot +0x88 0x11bec4

    HEADER_INLINE CustomSceneNodeAnimatorMixer(); // 0x8500a
    void AddFilter(int, const std::vector<CContainerFilterNode> &); // 0x11b45c

    std::vector<std::vector<float> > m_unk_88; // +0x88
    std::vector<std::vector<float> > m_unk_94; // +0x94
    bool m_unk_A0; // +0xA0
};
SIZE_IS(CustomSceneNodeAnimatorMixer, 0xAC);
AT(CustomSceneNodeAnimatorMixer, m_unk_A0, 0xA0);

inline CustomSceneNodeAnimatorMixer::CustomSceneNodeAnimatorMixer() : m_unk_A0(false)
{
}
