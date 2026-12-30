#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderCursorInterface.h"

namespace vox {
// size 0x4C
struct DecoderMPC8Cursor : vox::DecoderCursorInterface {
    virtual ~DecoderMPC8Cursor(); // slot +0x00 0x1e04d6
    virtual int Decode(void *, int); // slot +0x10 0x1e06fc
    virtual bool HasData(); // slot +0x18 0x1e040c
    virtual int Seek(unsigned int); // slot +0x28 0x1e0450

    DecoderMPC8Cursor(vox::DecoderInterface *, vox::StreamCursorInterface *); // 0x1e0542

    unsigned int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    vox::StreamCursorInterface *m_streamCursorInterface; // +0x44
    glitch::core::stringw *m_unk_48; // +0x48
};
}
SIZE_IS(vox::DecoderMPC8Cursor, 0x4C);
AT(vox::DecoderMPC8Cursor, m_unk_20, 0x20);
AT(vox::DecoderMPC8Cursor, m_unk_34, 0x34);
AT(vox::DecoderMPC8Cursor, m_unk_48, 0x48);
