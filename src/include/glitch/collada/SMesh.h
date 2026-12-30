#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/SEffectList.h"
#include "glitch/core/SSharedString.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "glitch/video/CMaterialRendererManager.h"

namespace glitch { namespace collada {
// size about 0x58 (never allocated alone)
struct SMesh {

    glitch::core::detail::SSharedStringHeapEntry::SData *m_data; // +0x0
    glitch::core::SSharedString m_sharedString; // +0x4
    glitch::collada::SEffectList::SEntry m_entry; // +0x8
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    float m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    std::map<glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef, std::less<glitch::core::SSharedString>, glitch::core::SProcessBufferAllocator<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > > m_unk_34; // +0x34
    int m_unk_4C; // +0x4C
    char pad_50[4]; // +0x50
    std::_Rb_tree_node_base *m_unk_54; // +0x54
};
}}
SIZE_IS(glitch::collada::SMesh, 0x58); // estimated
AT(glitch::collada::SMesh, m_data, 0x0);
AT(glitch::collada::SMesh, m_unk_24, 0x24);
AT(glitch::collada::SMesh, m_unk_54, 0x54);
