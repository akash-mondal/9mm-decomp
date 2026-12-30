#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace pixel_format { namespace {
// size not seen
struct SPackedConverterBase {

    static int OneBitCvtTable; // 0x496594
    static unsigned char TwoBitsCvtTable[8]; // 0x496598
    static unsigned char FourBitsCvtTable[32]; // 0x4965a0
};
}}}}
