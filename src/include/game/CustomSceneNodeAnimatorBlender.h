#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CustomSceneNodeAnimatorFilter.h"
#include "glitch/collada/CSceneNodeAnimatorBlender.h"

// size 0x90
struct CustomSceneNodeAnimatorBlender : glitch::collada::CSceneNodeAnimatorBlender, CustomSceneNodeAnimatorFilter {
    HEADER_INLINE virtual ~CustomSceneNodeAnimatorBlender() HEADER_EMPTY_BODY // slot +0x08 0x11c9a8
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x11c09a
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x11b568
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x11b698

    CustomSceneNodeAnimatorBlender(); // 0x11b20a
    void setAdditiveAnimator(bool); // 0x11a8b6
    void fakeCompile(); // 0x11b40e

    FORCE_INLINE bool hasBlendController() const { return m_blendController != NULL; }

    BlendController *m_blendController; // +0x80
    bool m_additiveAnimator; // +0x84
};
SIZE_IS(CustomSceneNodeAnimatorBlender, 0x90);
AT(CustomSceneNodeAnimatorBlender, m_unk_4, 0x74);
AT(CustomSceneNodeAnimatorBlender, m_unk_8, 0x78);
AT(CustomSceneNodeAnimatorBlender, m_blendController, 0x80);
AT(CustomSceneNodeAnimatorBlender, m_additiveAnimator, 0x84);
