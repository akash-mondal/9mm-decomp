#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size 0x28
struct CPakReader : glitch::IReferenceCounted {
    virtual ~CPakReader(); // slot +0x00 0x32b38c
    virtual glitch::io::IReadFile *openFile(const char *); // slot +0x0C 0x32b472

    CPakReader(glitch::io::IReadFile *, bool, bool); // 0x32b64e
    glitch::io::IReadFile *openFile(int); // 0x32b1d2
    void deletePathFromFilename(glitch::core::stringc &); // 0x32b228
    void extractFilename(glitch::io::SPakFileEntry *); // 0x32b260
    int findFile(const char *); // 0x32b3c6
    bool scanLocalHeader(); // 0x32b4a8

    glitch::io::IReadFile *m_readFile; // +0x8
    int m_unk_C; // +0xC
    long m_unk_10; // +0x10
    unsigned int m_unk_14; // +0x14
    std::vector<glitch::io::SPakFileEntry, glitch::core::SAllocator<glitch::io::SPakFileEntry> > m_unk_18; // +0x18
    bool m_unk_24; // +0x24
    bool m_unk_25; // +0x25
};
}}
SIZE_IS(glitch::io::CPakReader, 0x28);
AT(glitch::io::CPakReader, m_readFile, 0x8);
AT(glitch::io::CPakReader, m_unk_14, 0x14);
AT(glitch::io::CPakReader, m_unk_25, 0x25);
