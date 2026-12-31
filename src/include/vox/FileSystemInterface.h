#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x14 (never allocated alone)
struct FileSystemInterface {
    FileSystemInterface() : m_unk_4(false), m_zipReader(0) {}
    virtual ~FileSystemInterface(); // slot +0x00 0x1cd64e
    virtual vox::FileInterface *OpenFile(char *, vox::VoxFileAccessMode); // slot +0x08 0x1cd446
    virtual int CloseFile(vox::FileInterface *); // slot +0x0C 0x1cd278
    virtual int SetArchive(const char *, bool, bool, bool); // slot +0x10 0x1cd308
    virtual int PushDirectory(char *); // slot +0x14 0x1cd71a
    virtual int PopDirectory(); // slot +0x18 0x1cd6e0

    static void DestroyInstance() throw(); // 0x1cd2b8
    static vox::FileSystemStdio *GetInstance(); // 0x1cd2e8

    static vox::FileSystemStdio *m_instance; // 0x519224
    static unsigned char m_IOFunc[48]; // 0x598670

    bool m_unk_4; // +0x4
    vox::CZipReader *m_zipReader; // +0x8
    std::list<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, vox::SAllocator<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > > > m_unk_C; // +0xC
};
}
SIZE_IS(vox::FileSystemInterface, 0x14); // estimated
AT(vox::FileSystemInterface, m_unk_4, 0x4);
AT(vox::FileSystemInterface, m_unk_C, 0xC);
