#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CFileSystem.h"

// size 0x3C
struct CCustomFileSystem : glitch::io::CFileSystem {
    virtual ~CCustomFileSystem(); // slot +0x00 0x29a8a
    virtual glitch::io::IReadFile *createAndOpenFile(const char *); // slot +0x0C 0x29c5a
    virtual glitch::io::CWriteFile *createAndWriteFile(const char *, bool); // slot +0x14 0x29fce
    virtual bool removeFileArchive(const char *); // slot +0x28 0x29b46
    virtual glitch::core::stringc getAbsolutePath(const glitch::core::stringc &) const; // slot +0x34 0x2995a
    virtual bool existFile(const char *) const; // slot +0x44 0x29ea6
    virtual bool addCustomPakArchive(const char *, bool, bool); // slot +0x74 0x29986

    CCustomFileSystem(); // 0x29b04
    int customCreateAndOpenFile(const char *); // 0x29a3a

    char pad_2C[1]; // +0x2C
    bool m_unk_2D; // +0x2D
    std::vector<CCustomPakReader *, glitch::core::SAllocator<CCustomPakReader *> > m_unk_30; // +0x30
};
SIZE_IS(CCustomFileSystem, 0x3C);
AT(CCustomFileSystem, m_unk_2D, 0x2D);
AT(CCustomFileSystem, m_unk_30, 0x30);
