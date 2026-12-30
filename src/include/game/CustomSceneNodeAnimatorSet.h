#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CustomSceneNodeAnimatorFilter.h"
#include "glitch/collada/CSceneNodeAnimatorSet.h"

// size 0xEC
struct CustomSceneNodeAnimatorSet : glitch::collada::CSceneNodeAnimatorSet, CustomSceneNodeAnimatorFilter {
    virtual ~CustomSceneNodeAnimatorSet(); // slot +0x08 0x11c804
    virtual int getType() const; // slot +0x24 0x11c090
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x11af52
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x11b986
    virtual bool isTrackEnabled(int); // slot +0x80 0x11a622

    CustomSceneNodeAnimatorSet(const boost::intrusive_ptr<glitch::collada::CAnimationSet> &); // 0x11bd7c
    float updateMotionNode(); // 0x11a62c
    void setMotionParam(int); // 0x11a786
    void updateRotationNode(); // 0x11a794
    void setDeltaAnimator(bool); // 0x11a8a4
    glitch::core::vector3df getMotionNodeOffset(); // 0x11a8c8
    void removeBuffers(); // 0x11a8f0
    void setAnimation(int, bool, float); // 0x11a9aa
    int getAnimationId(const char *); // 0x11ab64
    void setAnimation(const char *, bool, float); // 0x11abfe
    void duplicate(CustomSceneNodeAnimatorSet *); // 0x11ac56
    void syncTo(CustomSceneNodeAnimatorSet *, int); // 0x11ae56
    int getClipEnd(int); // 0x11b156
    int getClipStart(int); // 0x11b1b0
    void setRotationNode(const char *); // 0x11bc20
    void setMotionNode(const char *); // 0x11bc8a

    bool m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_motionParam; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    float m_unk_80; // +0x80
    float m_unk_84; // +0x84
    float m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    float m_unk_90; // +0x90
    float m_unk_94; // +0x94
    float m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
    int m_unk_A0; // +0xA0
    int m_unk_A4; // +0xA4
    float m_unk_A8; // +0xA8
    float m_unk_AC; // +0xAC
    float m_unk_B0; // +0xB0
    float m_unk_B4; // +0xB4
    float m_unk_B8; // +0xB8
    float m_unk_BC; // +0xBC
    float m_unk_C0; // +0xC0
    float m_unk_C4; // +0xC4
    float m_unk_C8; // +0xC8
    float m_unk_CC; // +0xCC
    float m_unk_D0; // +0xD0
    float m_unk_D4; // +0xD4
    bool m_deltaAnimator; // +0xD8
    int m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
};
SIZE_IS(CustomSceneNodeAnimatorSet, 0xEC);
AT(CustomSceneNodeAnimatorSet, m_unk_5C, 0x5C);
AT(CustomSceneNodeAnimatorSet, m_unk_A0, 0xA0);
AT(CustomSceneNodeAnimatorSet, m_unk_E0, 0xE0);
