#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/SProfile.h"

namespace glitch { namespace collada {
// size about 0x4 (never allocated alone)
struct SEffect {
    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    glitch::collada::SProfile<glitch::collada::SRenderStatesGLES> m_profileGLES; // +0x8
    char pad_18[8]; // +0x18
    glitch::collada::SProfile<glitch::collada::SRenderStatesProgrammable> m_profileGLES2; // +0x20
    char pad_30[0x44]; // +0x30
};
}}
