#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x60 (never allocated alone)
struct png_struct_def {

    char pad_0[92]; // +0x0
    int m_unk_5C; // +0x5C
};
SIZE_IS(png_struct_def, 0x60); // estimated
AT(png_struct_def, m_unk_5C, 0x5C);
