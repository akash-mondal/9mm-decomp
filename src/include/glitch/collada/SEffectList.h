#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x14 (never allocated alone)
struct SEffectList {
    struct SEntry;
    // size about 0xC (never allocated alone)
    struct SEntry {

        glitch::video::SRenderPass *m_unk_0; // +0x0
        int m_unk_4; // +0x4
        glitch::video::SRenderPass *m_unk_8; // +0x8
    };
    HEADER_INLINE SEffectList(const glitch::collada::CColladaDatabase &, glitch::collada::SEffect *); // 0x2d4ce4

    std::list<glitch::collada::SEffectList::SEntry, glitch::core::SProcessBufferAllocator<glitch::collada::SEffectList::SEntry> > m_unk_0; // +0x0
    char pad_8[8]; // +0x8
    int m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::collada::SEffectList, 0x14); // estimated
AT(glitch::collada::SEffectList, m_unk_0, 0x0);
AT(glitch::collada::SEffectList, m_unk_10, 0x10);
SIZE_IS(glitch::collada::SEffectList::SEntry, 0xC); // estimated
AT(glitch::collada::SEffectList::SEntry, m_unk_0, 0x0);
AT(glitch::collada::SEffectList::SEntry, m_unk_8, 0x8);
