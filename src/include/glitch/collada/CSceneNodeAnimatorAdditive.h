#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CSceneNodeAnimatorBlender.h"

namespace glitch { namespace collada {
// size 0x78
struct CSceneNodeAnimatorAdditive : glitch::collada::CSceneNodeAnimatorBlender {
    HEADER_INLINE virtual ~CSceneNodeAnimatorAdditive() HEADER_EMPTY_BODY // slot +0x08 0x3a07c6
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x3a05ac
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x3a0676

    CSceneNodeAnimatorAdditive() {} // 0xb5a9c
};
}}
SIZE_IS(glitch::collada::CSceneNodeAnimatorAdditive, 0x78);
