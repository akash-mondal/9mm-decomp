#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IWriteFile.h"

namespace glitch { namespace io {
// size 0x14
struct CWriteFile : glitch::io::IWriteFile {
    virtual ~CWriteFile(); // slot +0x00 0x32ce1a
    virtual unsigned int write(const void *, unsigned int); // slot +0x0C 0x32cd98
    virtual void flush(); // slot +0x10 0x32cd64
    virtual bool seek(long, bool = false); // slot +0x14 0x32cdd0
    virtual long getPos() const; // slot +0x18 0x32cd82
    virtual const char *getFileName() const; // slot +0x1C 0x32cd58
    virtual const char *getFullPath() const; // slot +0x20 0x32ce0c

    CWriteFile(const char *, bool); // 0x32cf42
    bool isOpen() const { return m_file != 0; }
    void openFile(bool); // 0x32ce64

    glitch::core::stringc m_pos; // +0x8
    boost::intrusive_ptr<glitch::io::CFile> m_file; // +0xC
    int m_size; // +0x10
};
}}
SIZE_IS(glitch::io::CWriteFile, 0x14);
