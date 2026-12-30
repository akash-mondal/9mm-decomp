#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/io/IReadFile.h"

namespace glitch { namespace io {
// size 0x2C
struct CZipReader : glitch::IReferenceCounted {
    virtual ~CZipReader(); // slot +0x00 0x331fae
    virtual glitch::io::IReadFile *openFile(const char *); // slot +0x0C 0x3320aa

    CZipReader(glitch::io::IReadFile *, bool, bool, unsigned int); // 0x33243c
    static bool isValid(glitch::io::IReadFile *); // 0x331b12
    int releaseUnusedPoolHandles(); // 0x331bb2
    glitch::io::IReadFile *openFile(int); // 0x331c1e
    int findFile(const char *) const; // 0x332010
    void extractFilename(glitch::io::SZipFileEntry *); // 0x3320e0
    bool scanLocalHeader(); // 0x3321de
    const char *getFileName() const { return m_readFile ? m_readFile->getFileName() : 0; }
    void init(bool, bool, unsigned int); // 0x3323b8

    glitch::io::IReadFile *m_readFile; // +0x8
    int m_unk_C; // +0xC
    std::vector<glitch::io::SZipFileEntry, glitch::core::SAllocator<glitch::io::SZipFileEntry> > m_unk_10; // +0x10
    std::vector<glitch::io::IReadFile *, glitch::core::SAllocator<glitch::io::IReadFile *> > m_unk_1C; // +0x1C
    unsigned int m_unk_28; // +0x28
};
}}
SIZE_IS(glitch::io::CZipReader, 0x2C);
AT(glitch::io::CZipReader, m_readFile, 0x8);
AT(glitch::io::CZipReader, m_unk_10, 0x10);
AT(glitch::io::CZipReader, m_unk_28, 0x28);
