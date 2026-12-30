#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

// size 0x30
struct CCustomPakReader : glitch::IReferenceCounted {
    virtual ~CCustomPakReader(); // slot +0x00 0x2aa3a
    virtual int openFile(const char *); // slot +0x0C 0x2ac74

    CCustomPakReader(glitch::io::IReadFile *, bool, bool); // 0x2ab04
    glitch::io::CLimitReadFile *openFile(int); // 0x2a616
    bool scanLocalHeader(); // 0x2a7f8
    int findFile(const char *); // 0x2abb0

    glitch::io::IReadFile *m_readFile; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    glitch::core::stringw *m_unk_1C; // +0x1C
    std::vector<SCustomPakFileEntry, glitch::core::SAllocator<SCustomPakFileEntry> > m_unk_20; // +0x20
    bool m_unk_2C; // +0x2C
    bool m_unk_2D; // +0x2D
};
SIZE_IS(CCustomPakReader, 0x30);
AT(CCustomPakReader, m_readFile, 0x8);
AT(CCustomPakReader, m_unk_18, 0x18);
AT(CCustomPakReader, m_unk_2D, 0x2D);
