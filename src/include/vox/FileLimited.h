#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/FileInterface.h"

namespace vox {
// size 0x1C
struct FileLimited : vox::FileInterface {
    HEADER_INLINE virtual ~FileLimited(); // slot +0x00 0x1cda0a
    virtual int Read(void *, int, int); // slot +0x08 0x1cd132
    virtual int Seek(int, vox::VoxFileSeekOrigin); // slot +0x0C 0x1cd1c4
    virtual int Tell(); // slot +0x10 0x1cd26c
    HEADER_INLINE virtual bool Write(const void *, int, int); // slot +0x14 0x1cd782

    FileLimited(void *, const char *, int, int); // 0x1cd3c4

    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
};
}
SIZE_IS(vox::FileLimited, 0x1C);
AT(vox::FileLimited, m_unk_10, 0x10);
AT(vox::FileLimited, m_unk_18, 0x18);
