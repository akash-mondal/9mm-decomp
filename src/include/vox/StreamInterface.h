#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x10 (never allocated alone)
struct StreamInterface {
    virtual ~StreamInterface() {} // slot +0x00
    HEADER_INLINE virtual void Init(); // slot +0x08 0x1dd6f6
    HEADER_INLINE virtual void Shutdown(); // slot +0x0C 0x1dd6fc
    HEADER_INLINE virtual int Size(); // slot +0x10 0x1dd702
    virtual vox::StreamCursorInterface *CreateNewCursor() = 0; // slot +0x14
    virtual void DestroyCursor(vox::StreamCursorInterface *) = 0; // slot +0x18
    virtual bool GetType() = 0; // slot +0x1C

    int m_unk_4; // +0x4
    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    char pad_D[3]; // +0xD
};
}
SIZE_IS(vox::StreamInterface, 0x10); // estimated
AT(vox::StreamInterface, m_unk_4, 0x4);
AT(vox::StreamInterface, m_unk_C, 0xC);
