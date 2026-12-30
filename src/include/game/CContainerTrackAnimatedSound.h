#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerTrackAnimatedSound {
    void Load(CMemoryStream *); // 0x8ddfa

    CContainerTrackAnimatedSoundEvent *m_unk_0; // +0x0
    CContainerTrackAnimatedSoundEvent *m_unk_4; // +0x4
    char pad_8[4]; // +0x8
};
SIZE_IS(CContainerTrackAnimatedSound, 0xC);
AT(CContainerTrackAnimatedSound, m_unk_0, 0x0);
AT(CContainerTrackAnimatedSound, m_unk_4, 0x4);
