#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/SAnimationClip.h"

namespace glitch { namespace collada {
// size about 0x10 (never allocated alone)
struct SAnimationBlockSearchKey {
    HEADER_INLINE SAnimationBlockSearchKey(const glitch::collada::CColladaDatabase &, int, int); // 0x2ed7ae

    SAnimationBlockSearchKey(const glitch::collada::CColladaDatabase &database, const glitch::collada::SAnimationClip *clip, int time) : m_colladaDatabase(database), m_animationClip(clip)
    {
        const int start = std::max(clip->m_unk_4, time);
        m_unk_C = start >= clip->m_unk_8 ? clip->m_unk_8 : start;
    }
    glitch::collada::CColladaDatabase m_colladaDatabase; // +0x0
    const glitch::collada::SAnimationClip *m_animationClip; // +0x8
    int m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::collada::SAnimationBlockSearchKey, 0x10); // estimated
AT(glitch::collada::SAnimationBlockSearchKey, m_colladaDatabase, 0x0);
AT(glitch::collada::SAnimationBlockSearchKey, m_unk_C, 0xC);
