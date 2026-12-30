#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/VoxMSWavSubDecoder.h"
#include "vox/FmtExtendedInfos.h"

namespace vox {
// size 0x450
struct VoxMSWavSubDecoderMSADPCM : vox::VoxMSWavSubDecoder {
    virtual ~VoxMSWavSubDecoderMSADPCM(); // slot +0x00 0x1fa3a6
    virtual int Decode(void *, int); // slot +0x08 0x1fa896
    virtual int Seek(unsigned int); // slot +0x0C 0x1fa9a6
    virtual bool HasData(); // slot +0x10 0x1fa300

    VoxMSWavSubDecoderMSADPCM(vox::StreamCursorInterface *, vox::WaveChunk *); // 0x1fa3dc
    int DecodeBlock(void *); // 0x1fa5a2

    short *m_unk_2C; // +0x2C
    unsigned int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    unsigned int m_unk_40; // +0x40
    unsigned char *m_unk_44; // +0x44
    vox::FmtExtendedInfos m_formatInfos; // +0x48
};
}
SIZE_IS(vox::VoxMSWavSubDecoderMSADPCM, 0x450);
AT(vox::VoxMSWavSubDecoderMSADPCM, m_unk_2C, 0x2C);
