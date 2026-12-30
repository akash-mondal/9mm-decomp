#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IReadFile.h"

namespace glitch { namespace io {
// size 0x24
struct CLimitReadFile : glitch::io::IReadFile {
    virtual ~CLimitReadFile(); // slot +0x00 0x32a9c8
    virtual unsigned int read(void *, unsigned int); // slot +0x0C 0x32a788
    virtual bool readAsync(void *, unsigned int, void (*)(int, int, glitch::io::IReadFile *, void *), void *); // slot +0x10 0x32a804
    virtual bool readAsync(void *, unsigned int, long, void (*)(int, int, glitch::io::IReadFile *, void *), void *); // slot +0x14 0x32a84a
    virtual bool seek(long, bool); // slot +0x18 0x32a8b6
    virtual glitch::io::IReadFile *clone(bool) const; // slot +0x1C 0x32ab6c
    virtual unsigned int getSize() const; // slot +0x20 0x32a936
    virtual long getPos() const; // slot +0x24 0x32a944
    virtual char *getFileName() const; // slot +0x28 0x32a95e
    virtual char *getFullPath() const; // slot +0x2C 0x32a952

    CLimitReadFile(glitch::io::IReadFile *, long, const char *, const char *, bool); // 0x32aadc
    CLimitReadFile(glitch::io::IReadFile *, long, const char *); // 0x32abf6
    void init(glitch::io::IReadFile *, long, const char *, bool); // 0x32aa28

    glitch::core::stringc m_fileName; // +0xC
    glitch::core::stringc m_fullPath; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    glitch::io::IReadFile *m_readFile; // +0x1C
    int m_unk_20; // +0x20
};
}}
SIZE_IS(glitch::io::CLimitReadFile, 0x24);
AT(glitch::io::CLimitReadFile, m_fileName, 0xC);
AT(glitch::io::CLimitReadFile, m_unk_18, 0x18);
AT(glitch::io::CLimitReadFile, m_unk_20, 0x20);
