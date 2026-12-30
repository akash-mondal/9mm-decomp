#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct AdpcmDecoder {
    HEADER_INLINE static void DecodeAdpcm(int, AdpcmState *, short *, int, int); // 0x1f2034

    static unsigned char cAdpcmIndexTable[32]; // 0x478fa0
    static unsigned char cAdpcmStepSizeTable[192]; // 0x478fc0
};
