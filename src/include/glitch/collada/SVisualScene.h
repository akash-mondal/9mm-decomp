#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x10 (never allocated alone)
struct SVisualScene {

    const char *m_unk_0; // +0x0
    const char *m_unk_4; // +0x4
    int m_unk_8; // +0x8
    glitch::collada::SNode *m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::collada::SVisualScene, 0x10); // estimated
AT(glitch::collada::SVisualScene, m_unk_4, 0x4);
AT(glitch::collada::SVisualScene, m_unk_C, 0xC);
