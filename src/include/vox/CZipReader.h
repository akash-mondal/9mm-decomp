#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/StringComp.h"

namespace vox {
// size 0x28
struct CZipReader {
    virtual ~CZipReader(); // slot +0x00 0x1ce02e
    virtual bool getFileInfo(const char *, int &, int &); // slot +0x08 0x1cdb00

    CZipReader(const char *, bool, bool); // 0x1cdf80
    void deletePathFromFilename(std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > &); // 0x1cdac8
    void extractFilename(vox::SZipFileEntry *); // 0x1cdc36
    bool scanLocalHeader(); // 0x1cdd6e

    vox::FileInterface *m_fileInterface; // +0x4
    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    bool m_unk_D; // +0xD
    std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, vox::SZipFileEntry, vox::StringComp, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, vox::SZipFileEntry> > > m_unk_10; // +0x10
};
}
SIZE_IS(vox::CZipReader, 0x28);
AT(vox::CZipReader, m_fileInterface, 0x4);
AT(vox::CZipReader, m_unk_C, 0xC);
AT(vox::CZipReader, m_unk_10, 0x10);
