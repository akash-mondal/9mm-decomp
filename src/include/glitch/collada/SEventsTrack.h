#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x18 (never allocated alone)
struct SEventsTrack {
    enum { TIME_FRAMES_8BIT = 1, TIME_FRAMES_16BIT = 3, TIME_MILLISECONDS = 4 }; // type of the times
    struct SEvents {
        int m_count; // +0x0
        const char **m_names; // +0x4
    };

    int m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    const void *m_unk_C; // +0xC
    int m_unk_10; // +0x10
    const SEvents *m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::collada::SEventsTrack, 0x18); // estimated
AT(glitch::collada::SEventsTrack, m_unk_0, 0x0);
AT(glitch::collada::SEventsTrack, m_unk_C, 0xC);
AT(glitch::collada::SEventsTrack, m_unk_14, 0x14);
