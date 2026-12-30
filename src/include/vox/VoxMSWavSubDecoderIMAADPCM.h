#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/VoxMSWavSubDecoder.h"
#include "game/AdpcmState.h"

namespace vox {
// size 0x6C
struct VoxMSWavSubDecoderIMAADPCM : vox::VoxMSWavSubDecoder {
    virtual ~VoxMSWavSubDecoderIMAADPCM(); // slot +0x00 0x1f1e3c
    virtual int Decode(void *, int); // slot +0x08 0x1f1c3a
    virtual int Seek(unsigned int); // slot +0x0C 0x1f1d4a
    virtual bool HasData(); // slot +0x10 0x1f1a52

    VoxMSWavSubDecoderIMAADPCM(vox::StreamCursorInterface *, vox::WaveChunk *); // 0x1f1e8e
    int DecodeBlock(void *); // 0x1f1ac4

    AdpcmState m_unk_2A[8]; // +0x2A
    short *m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    unsigned int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    unsigned int m_unk_64; // +0x64
    unsigned char *m_unk_68; // +0x68
};
}
SIZE_IS(vox::VoxMSWavSubDecoderIMAADPCM, 0x6C);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_2A, 0x2A);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_4C, 0x4C);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_50, 0x50);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_54, 0x54);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_58, 0x58);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_5C, 0x5C);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_60, 0x60);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_64, 0x64);
AT(vox::VoxMSWavSubDecoderIMAADPCM, m_unk_68, 0x68);
