#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationBlock.h"
#include "glitch/collada/SAnimationSegment.h"

namespace glitch { namespace collada {
// size not seen
struct CAnimationBlockSearchCompare {
    bool operator()(const CAnimationBlock *a, const CAnimationBlock *b) const
    {
        const bool loadedA = a->m_colladaDatabase.m_resFile != 0;
        const bool loadedB = b->m_colladaDatabase.m_resFile != 0;
        return loadedA < loadedB || (loadedA == loadedB && (a->m_animationClip < b->m_animationClip || (a->m_animationClip == b->m_animationClip && a->m_animationSegment->m_unk_0 < b->m_animationSegment->m_unk_0)));
    }
};
}}
