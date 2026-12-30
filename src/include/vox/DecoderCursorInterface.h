#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/TrackParams.h"

namespace vox {
// size about 0x20 (never allocated alone)
struct DecoderCursorInterface {
    virtual ~DecoderCursorInterface() {} // slot +0x00
    HEADER_INLINE virtual void Init(); // slot +0x08 0x1e2c2e
    HEADER_INLINE virtual void Shutdown(); // slot +0x0C 0x1e2c34
    virtual int Decode(void *, int) = 0; // slot +0x10
    HEADER_INLINE virtual int DecodeRef(void *&, int); // slot +0x14 0x1e2c3a
    virtual bool HasData() = 0; // slot +0x18
    HEADER_INLINE virtual void Reset(); // slot +0x1C 0x1e2c50
    HEADER_INLINE virtual int GetRewindLimit(); // slot +0x20 0x1e2c6c
    HEADER_INLINE virtual void Rewind(int); // slot +0x24 0x1e2c74
    virtual int Seek(unsigned int) = 0; // slot +0x28
    HEADER_INLINE virtual void SetLoop(bool); // slot +0x2C 0x1e2c7a
    HEADER_INLINE virtual vox::StreamCursorInterface *GetStreamCursor(); // slot +0x30 0x1e2c88
    HEADER_INLINE virtual bool AllowBufferReference(); // slot +0x34 0x1e2c94

    DecoderCursorInterface() {}
    DecoderCursorInterface(vox::DecoderInterface *decoder, vox::StreamCursorInterface *stream) : m_decoderInterface(decoder), m_streamCursor(stream), m_loop(false) {}

    vox::TrackParams m_trackParams; // +0x4
    vox::DecoderInterface *m_decoderInterface; // +0x14
    vox::StreamCursorInterface *m_streamCursor; // +0x18
    bool m_loop; // +0x1C
    char pad_1D[3]; // +0x1D
};
}
SIZE_IS(vox::DecoderCursorInterface, 0x20); // estimated
AT(vox::DecoderCursorInterface, m_trackParams, 0x4);
AT(vox::DecoderCursorInterface, m_loop, 0x1C);
