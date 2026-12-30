#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "glitch/core/vector3d.h"

// size 0x38
struct HitIndicator {
    HitIndicator(const char *name, bool flag) : m_flashCharacter(name, flag), m_unk_28() {}

    FlashCharacter m_flashCharacter; // +0x0
    glitch::core::vector3df m_unk_28; // +0x28
    int m_unk_34; // +0x34
};
SIZE_IS(HitIndicator, 0x38);
AT(HitIndicator, m_unk_28, 0x28);
AT(HitIndicator, m_unk_34, 0x34);
