#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size 0x10
struct FileInterface {
    HEADER_INLINE virtual ~FileInterface(); // slot +0x00 0x1cd9be
    virtual int Read(void *, int, int); // slot +0x08 0x1cd044
    virtual int Seek(int, vox::VoxFileSeekOrigin); // slot +0x0C 0x1cd094
    virtual int Tell(); // slot +0x10 0x1cd0be
    virtual int Write(const void *, int, int); // slot +0x14 0x1cd0e2
    HEADER_INLINE virtual char *GetFilePath(); // slot +0x18 0x1cd78a
    HEADER_INLINE virtual void *GetFilePtr(); // slot +0x1C 0x1cd776

    FileInterface() {}
    FileInterface(void *file, const char *path) : m_filePtr(file), m_unk_C(0) { if (path) m_filePath.assign(path); } // only inlined in the original

    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_filePath; // +0x4
    void *m_filePtr; // +0x8
    int m_unk_C; // +0xC
};
}
SIZE_IS(vox::FileInterface, 0x10);
AT(vox::FileInterface, m_filePath, 0x4);
AT(vox::FileInterface, m_unk_C, 0xC);
