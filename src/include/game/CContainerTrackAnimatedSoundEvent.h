#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x14
struct CContainerTrackAnimatedSoundEvent {
    CContainerTrackAnimatedSoundEvent(); // 0x89700
    CContainerTrackAnimatedSoundEvent(const CContainerTrackAnimatedSoundEvent &); // 0x8d228
    ~CContainerTrackAnimatedSoundEvent() throw() __attribute__((noinline)); // 0x8d292
    CContainerTrackAnimatedSoundEvent &operator=(const CContainerTrackAnimatedSoundEvent &); // 0x8abf8
    void Load(CMemoryStream *); // 0x8ae0a

    glitch::core::stringc m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
    bool m_unk_10; // +0x10
};
SIZE_IS(CContainerTrackAnimatedSoundEvent, 0x14);
AT(CContainerTrackAnimatedSoundEvent, m_unk_0, 0x0);
AT(CContainerTrackAnimatedSoundEvent, m_unk_8, 0x8);
AT(CContainerTrackAnimatedSoundEvent, m_unk_10, 0x10);
