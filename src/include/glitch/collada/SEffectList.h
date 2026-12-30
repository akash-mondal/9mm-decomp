#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CColladaDatabase.h"

namespace glitch { namespace collada {
// size about 0x14 (never allocated alone)
struct SEffectList {
    struct SEntry;
    // size about 0xC (never allocated alone)
    struct SEntry {
        SEntry(const glitch::collada::CColladaDatabase &database, glitch::collada::SEffect *effect) : m_colladaDatabase(database), m_effect(effect) {}

        glitch::collada::CColladaDatabase m_colladaDatabase; // +0x0
        glitch::collada::SEffect *m_effect; // +0x8
    };
    HEADER_INLINE SEffectList(const glitch::collada::CColladaDatabase &, glitch::collada::SEffect *); // 0x2d4ce4

    std::list<glitch::collada::SEffectList::SEntry, glitch::core::SProcessBufferAllocator<glitch::collada::SEffectList::SEntry> > m_unk_0; // +0x0

};
}}
