#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/VoxMSWavSubDecoder.h"

namespace vox {
// size 0x2C
struct VoxMSWavSubDecoderPCM : vox::VoxMSWavSubDecoder {
    HEADER_INLINE virtual ~VoxMSWavSubDecoderPCM(); // slot +0x00 0x1f23fe
    virtual int Decode(void *, int); // slot +0x08 0x1f2224
    virtual int Seek(unsigned int); // slot +0x0C 0x1f215c
    virtual bool HasData(); // slot +0x10 0x1f2118

    VoxMSWavSubDecoderPCM(vox::StreamCursorInterface *, vox::WaveChunk *); // 0x1f2344

};
}
SIZE_IS(vox::VoxMSWavSubDecoderPCM, 0x2C);
