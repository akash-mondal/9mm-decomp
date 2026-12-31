#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CSceneNodeAnimatorSet.h"

namespace glitch { namespace collada {
// size 0x64
struct CSceneNodeAnimatorDelta : glitch::collada::CSceneNodeAnimatorSet {
    HEADER_INLINE virtual ~CSceneNodeAnimatorDelta() HEADER_EMPTY_BODY // slot +0x08 0x3a0c90
    virtual void computeAnimationValues(unsigned int); // slot +0x4C 0x3a0888
    virtual void applyAnimationValues(unsigned int); // slot +0x50 0x3a0a04

    CSceneNodeAnimatorDelta(const boost::intrusive_ptr<glitch::collada::CAnimationSet> &); // 0x3a0838

    int m_unk_58; // +0x58
};
}}
SIZE_IS(glitch::collada::CSceneNodeAnimatorDelta, 0x64);
AT(glitch::collada::CSceneNodeAnimatorDelta, m_unk_58, 0x58);
