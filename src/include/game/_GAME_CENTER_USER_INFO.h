#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct _GAME_CENTER_USER_INFO {

    const char *m_unk_0; // +0x0
};
SIZE_IS(_GAME_CENTER_USER_INFO, 0x4); // estimated
AT(_GAME_CENTER_USER_INFO, m_unk_0, 0x0);
