#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// Common part of the decoders for wave files.
struct VoxMSWavSubDecoder {
    VoxMSWavSubDecoder(vox::StreamCursorInterface *stream, vox::WaveChunk *chunk)
        : m_streamCursorInterface(stream),
          m_waveChunk(chunk),
          m_unk_C(0),
          m_unk_10(0),
          m_unk_14(0),
          m_unk_18(0),
          m_unk_1C(0),
          m_unk_20(0),
          m_unk_24(0),
          m_unk_28(false)
    {
    }
    virtual ~VoxMSWavSubDecoder() {} // slot +0x00
    virtual int Decode(void *, int) = 0; // slot +0x08
    virtual int Seek(unsigned int) = 0; // slot +0x0C
    virtual bool HasData() = 0; // slot +0x10

    void GoToNextDataChunk(); // 0x1f240c
    int GetDataSize() const;

    vox::StreamCursorInterface *m_streamCursorInterface; // +0x4
    vox::WaveChunk *m_waveChunk; // +0x8
    vox::DataNode *m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    unsigned int m_unk_1C; // +0x1C
    unsigned int m_unk_20; // +0x20
    unsigned int m_unk_24; // +0x24
    bool m_unk_28; // +0x28
};
}
SIZE_IS(vox::VoxMSWavSubDecoder, 0x2C);
