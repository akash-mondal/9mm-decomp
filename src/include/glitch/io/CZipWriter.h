#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x30 (never allocated alone)
struct CZipWriter : glitch::IReferenceCounted {
    virtual ~CZipWriter(); // slot +0x00 0x3afe4a

    CZipWriter(glitch::io::IWriteFile *); // 0x3afe88
    void close(); // 0x3afbc6
    void addNewFile(const glitch::core::stringc &, const void *, unsigned long); // 0x3afc88

    glitch::io::IWriteFile *m_writeFile; // +0x8
    bool m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    std::vector<glitch::io::SZIPCDFileHeader, glitch::core::SAllocator<glitch::io::SZIPCDFileHeader> > m_unk_18; // +0x18
    std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > m_unk_24; // +0x24
};
}}
SIZE_IS(glitch::io::CZipWriter, 0x30); // estimated
AT(glitch::io::CZipWriter, m_writeFile, 0x8);
AT(glitch::io::CZipWriter, m_unk_14, 0x14);
AT(glitch::io::CZipWriter, m_unk_24, 0x24);
