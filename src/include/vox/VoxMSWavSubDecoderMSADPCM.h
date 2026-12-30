#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size 0x450
struct VoxMSWavSubDecoderMSADPCM {
    virtual ~VoxMSWavSubDecoderMSADPCM(); // slot +0x00 0x1fa3a6
    virtual int Decode(void *, int); // slot +0x08 0x1fa896
    virtual int Seek(unsigned int); // slot +0x0C 0x1fa9a6
    virtual bool HasData(); // slot +0x10 0x1fa300

    VoxMSWavSubDecoderMSADPCM(vox::StreamCursorInterface *, vox::WaveChunk *); // 0x1fa3dc
    int DecodeBlock(void *); // 0x1fa5a2

    vox::StreamCursorInterface *m_streamCursorInterface; // +0x4
    vox::WaveChunk *m_waveChunk; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    bool m_unk_28; // +0x28
    glitch::core::stringw *m_unk_2C; // +0x2C
    unsigned int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    unsigned int m_unk_40; // +0x40
    glitch::core::stringw *m_unk_44; // +0x44
    unsigned short m_unk_48; // +0x48
    short m_unk_4A; // +0x4A
    unsigned short m_unk_4C; // +0x4C
    char pad_4E[1026]; // +0x4E
};
}
SIZE_IS(vox::VoxMSWavSubDecoderMSADPCM, 0x450);
AT(vox::VoxMSWavSubDecoderMSADPCM, m_streamCursorInterface, 0x4);
AT(vox::VoxMSWavSubDecoderMSADPCM, m_unk_2C, 0x2C);
AT(vox::VoxMSWavSubDecoderMSADPCM, m_unk_4C, 0x4C);
