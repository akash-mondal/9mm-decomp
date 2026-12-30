#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct CSoundInfo {
    int m_unk_0[3];
    glitch::core::stringc m_unk_C; // the list only shows that there is a string at +0xC; the size is not certain
};
