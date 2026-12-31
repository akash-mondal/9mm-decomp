#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationBlock.h"
#include "glitch/collada/SAnimationSegment.h"
#include "glitch/collada/SAnimationBlockSearchKey.h"

namespace glitch { namespace collada {
// size not seen
struct CAnimationBlockSearchCompare {
    bool operator()(const CAnimationBlock *a, const CAnimationBlock *b) const
    {
        const bool loadedA = a->m_colladaDatabase.m_resFile != 0;
        const bool loadedB = b->m_colladaDatabase.m_resFile != 0;
        const SAnimationClip *clipA = a->m_animationClip;
        const SAnimationClip *clipB = b->m_animationClip;
        return loadedA < loadedB || (loadedA == loadedB && (clipA < clipB || (clipA == clipB && a->m_animationSegment->m_unk_0 < b->m_animationSegment->m_unk_0)));
    }
};
// finds the block of a key, size not seen
struct CAnimationBlockSearch {
    bool operator()(const CAnimationBlock *block, const SAnimationBlockSearchKey &key) const
    {
        const bool loaded = block->m_colladaDatabase.m_resFile != 0;
        const bool wanted = key.m_colladaDatabase.m_resFile != 0;
        const SAnimationClip *clip = block->m_animationClip;
        const SAnimationClip *wantedClip = key.m_animationClip;
        return loaded < wanted || (loaded == wanted && (clip < wantedClip || (clip == wantedClip && block->m_animationSegment->m_unk_4 < key.m_unk_C)));
    }
};
}}
