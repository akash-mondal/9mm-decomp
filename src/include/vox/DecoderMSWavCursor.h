#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderCursorInterface.h"

namespace vox {
// size 0x28
struct DecoderMSWavCursor : vox::DecoderCursorInterface {
    virtual ~DecoderMSWavCursor(); // slot +0x00 0x1e0f5a
    virtual int Decode(void *, int); // slot +0x10 0x1e0e8a
    virtual bool HasData(); // slot +0x18 0x1e0a78
    virtual int Seek(unsigned int); // slot +0x28 0x1e0e24
    virtual void SetLoop(bool); // slot +0x2C 0x1e0dd4

    DecoderMSWavCursor(vox::DecoderInterface *, vox::StreamCursorInterface *); // 0x1e1028
    bool ParseFile(); // 0x1e0a98

    vox::WaveChunk *m_waveChunk; // +0x20
    vox::VoxMSWavSubDecoderPCM *m_voxMSWavSubDecoderPCM; // +0x24
};
}
SIZE_IS(vox::DecoderMSWavCursor, 0x28);
AT(vox::DecoderMSWavCursor, m_waveChunk, 0x20);
AT(vox::DecoderMSWavCursor, m_voxMSWavSubDecoderPCM, 0x24);
