#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x8 (never allocated alone)
struct STriggeredEvent {

    int m_unk_0; // time since the event in ms, +0x0
    const char *m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::collada::STriggeredEvent, 0x8); // estimated
AT(glitch::collada::STriggeredEvent, m_unk_4, 0x4);
