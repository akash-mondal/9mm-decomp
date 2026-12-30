#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IReadFile.h"

namespace glitch { namespace io {
// size 0x1C
struct CReadFile : glitch::io::IReadFile {
    struct SAsyncReadDesc;
    virtual ~CReadFile(); // slot +0x00 0x32be34
    virtual unsigned int read(void *, unsigned int); // slot +0x0C 0x32be7e
    virtual bool readAsync(void *, unsigned int, void (*)(int, int, glitch::io::IReadFile *, void *), void *); // slot +0x10 0x32bdc6
    virtual bool readAsync(void *, unsigned int, long, void (*)(int, int, glitch::io::IReadFile *, void *), void *); // slot +0x14 0x32bf76
    virtual bool seek(long, bool); // slot +0x18 0x32bf2c
    virtual glitch::io::IReadFile *clone(bool) const; // slot +0x1C 0x32c374
    virtual unsigned int getSize() const; // slot +0x20 0x32be0c
    virtual long getPos() const; // slot +0x24 0x32bf16
    virtual char *getFileName() const; // slot +0x28 0x32be18
    virtual char *getFullPath() const; // slot +0x2C 0x32bf68

    CReadFile(const char *, bool); // 0x32c1a0
    void openFile(); // 0x32c0c8
    static void aioSignalDone(int); // 0x32c25c

    static unsigned char AioReadInQueue[40]; // 0x598be0
    static glitch::core::stringw *AioReadInProgress; // 0x51cb7c
    static unsigned char OriginalSigAction[32]; // 0x598bc0

    glitch::ISharedObject<glitch::io::CFile> *m_unk_C; // +0xC
    int m_size; // +0x10
    glitch::core::stringc m_fileName; // +0x14
    bool m_unk_18; // +0x18
    char pad_19[3]; // +0x19
};
}}
SIZE_IS(glitch::io::CReadFile, 0x1C);
AT(glitch::io::CReadFile, m_unk_C, 0xC);
AT(glitch::io::CReadFile, m_unk_18, 0x18);
