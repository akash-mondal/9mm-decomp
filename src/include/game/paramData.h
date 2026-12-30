#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct paramData {

    int m_unk_0; // +0x0
};
SIZE_IS(paramData, 0x4);
AT(paramData, m_unk_0, 0x0);
