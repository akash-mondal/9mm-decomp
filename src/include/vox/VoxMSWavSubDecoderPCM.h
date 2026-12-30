#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size 0x2C
struct VoxMSWavSubDecoderPCM {
    HEADER_INLINE virtual ~VoxMSWavSubDecoderPCM(); // slot +0x00 0x1f23fe
    virtual bool Decode(void *, int); // slot +0x08 0x1f2224
    virtual int Seek(unsigned int); // slot +0x0C 0x1f215c
    virtual bool HasData(); // slot +0x10 0x1f2118

    VoxMSWavSubDecoderPCM(vox::StreamCursorInterface *, vox::WaveChunk *); // 0x1f2344

    vox::StreamCursorInterface *m_streamCursorInterface; // +0x4
    vox::WaveChunk *m_waveChunk; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    unsigned int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    unsigned int m_unk_24; // +0x24
    bool m_unk_28; // +0x28
};
}
SIZE_IS(vox::VoxMSWavSubDecoderPCM, 0x2C);
AT(vox::VoxMSWavSubDecoderPCM, m_streamCursorInterface, 0x4);
AT(vox::VoxMSWavSubDecoderPCM, m_unk_18, 0x18);
AT(vox::VoxMSWavSubDecoderPCM, m_unk_28, 0x28);
