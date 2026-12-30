#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CustomSceneNodeAnimatorFilter.h"
#include "glitch/collada/CSceneNodeAnimatorBlender.h"

// size 0x90
struct CustomSceneNodeAnimatorBlender : glitch::collada::CSceneNodeAnimatorBlender, CustomSceneNodeAnimatorFilter {
    virtual ~CustomSceneNodeAnimatorBlender(); // slot +0x08 0x11c9a8
    virtual int getType() const; // slot +0x24 0x11c09a
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x11b568
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x11b698

    CustomSceneNodeAnimatorBlender(); // 0x11b20a
    void setAdditiveAnimator(bool); // 0x11a8b6
    void fakeCompile(); // 0x11b40e

    bool m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    BlendController *m_blendController; // +0x80
    bool m_additiveAnimator; // +0x84
};
SIZE_IS(CustomSceneNodeAnimatorBlender, 0x90);
AT(CustomSceneNodeAnimatorBlender, m_unk_74, 0x74);
AT(CustomSceneNodeAnimatorBlender, m_unk_7C, 0x7C);
AT(CustomSceneNodeAnimatorBlender, m_additiveAnimator, 0x84);
