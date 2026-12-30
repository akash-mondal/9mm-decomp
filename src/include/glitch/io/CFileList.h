#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IFileList.h"

namespace glitch { namespace io {
// size 0x18
struct CFileList : glitch::io::IFileList {
    struct FileEntry;
    // size about 0x10 (never allocated alone)
    struct FileEntry {
        FileEntry() {}
        HEADER_INLINE FileEntry(const glitch::io::CFileList::FileEntry &); // 0x3282ec
        HEADER_IMPLICIT(HEADER_INLINE ~FileEntry();) // 0x328332
        HEADER_INLINE glitch::io::CFileList::FileEntry &operator=(const glitch::io::CFileList::FileEntry &); // 0x32826a

        bool operator<(const FileEntry &other) const // directories first
        {
            if (m_unk_C != other.m_unk_C)
                return m_unk_C;
            return strcasecmp(m_unk_0.c_str(), other.m_unk_0.c_str()) < 0;
        }

        glitch::core::stringc m_unk_0; // +0x0
        glitch::core::stringc m_unk_4; // +0x4
        int m_unk_8; // +0x8
        bool m_unk_C; // +0xC
        char pad_D[3]; // +0xD
    };
    HEADER_INLINE virtual ~CFileList(); // slot +0x00 0x328474
    virtual unsigned int getFileCount() const; // slot +0x0C 0x327f18
    virtual const char *getFileName(unsigned int) const; // slot +0x10 0x327ef2
    virtual const char *getFullFileName(unsigned int); // slot +0x14 0x327f54
    virtual bool isDirectory(unsigned int) const; // slot +0x18 0x327f2a

    CFileList(); // 0x327fea

    glitch::core::stringc m_unk_8; // +0x8
    std::vector<glitch::io::CFileList::FileEntry, glitch::core::SAllocator<glitch::io::CFileList::FileEntry> > m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::io::CFileList, 0x18);
AT(glitch::io::CFileList, m_unk_8, 0x8);
AT(glitch::io::CFileList, m_unk_C, 0xC);
SIZE_IS(glitch::io::CFileList::FileEntry, 0x10); // estimated
AT(glitch::io::CFileList::FileEntry, m_unk_0, 0x0);
AT(glitch::io::CFileList::FileEntry, m_unk_C, 0xC);
