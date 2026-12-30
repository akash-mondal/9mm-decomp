#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size 0x1C
struct CSceneNodeAnimatorDelete : glitch::scene::ISceneNodeAnimator {
    virtual ~CSceneNodeAnimatorDelete(); // slot +0x08 0x358d14
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x358c44
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x358dae
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x358e1a

    CSceneNodeAnimatorDelete(glitch::scene::CSceneManager *, unsigned int); // 0x358ca8

    unsigned int m_unk_C; // +0xC
    glitch::scene::CSceneManager *m_sceneManager; // +0x10
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorDelete, 0x1C);
AT(glitch::scene::CSceneNodeAnimatorDelete, m_unk_C, 0xC);
AT(glitch::scene::CSceneNodeAnimatorDelete, m_sceneManager, 0x10);
