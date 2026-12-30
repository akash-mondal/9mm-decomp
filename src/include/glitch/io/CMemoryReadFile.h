#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IReadFile.h"

namespace glitch { namespace io {
// size 0x24
struct CMemoryReadFile : glitch::io::IReadFile {
    virtual ~CMemoryReadFile(); // slot +0x00 0x32ae54
    virtual int read(void *, unsigned int); // slot +0x0C 0x32adfa
    virtual bool readAsync(void *, unsigned int, void (*)(int, int, glitch::io::IReadFile *, void *), void *); // slot +0x10 0x32ace8
    virtual bool readAsync(void *, unsigned int, long, void (*)(int, int, glitch::io::IReadFile *, void *), void *); // slot +0x14 0x32ad30
    virtual bool seek(long, bool = false); // slot +0x18 0x32ad8e
    virtual glitch::io::IReadFile *clone(bool) const; // slot +0x1C 0x32af6c
    virtual long getSize() const; // slot +0x20 0x32adb4
    virtual long getPos() const; // slot +0x24 0x32adc0
    virtual const char *getFileName() const; // slot +0x28 0x32ae48
    virtual char *getFullPath() const; // slot +0x2C 0x32adee
    virtual void *getBuffer(long *); // slot +0x30 0x32adcc
    virtual bool isAllInMemory() const; // slot +0x38 0x32ade4

    CMemoryReadFile();
    CMemoryReadFile(void *, long, const char *, bool); // 0x32aee6

    void *m_unk_C; // +0xC
    boost::shared_ptr<char> m_unk_10; // +0x10
    long m_size; // +0x18
    long m_pos; // +0x1C
    glitch::core::stringc m_fullPath; // +0x20
};
}}
SIZE_IS(glitch::io::CMemoryReadFile, 0x24);
AT(glitch::io::CMemoryReadFile, m_unk_C, 0xC);
AT(glitch::io::CMemoryReadFile, m_size, 0x18);
AT(glitch::io::CMemoryReadFile, m_fullPath, 0x20);
