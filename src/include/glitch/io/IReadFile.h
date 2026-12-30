#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0xC (never allocated alone)
struct IReadFile : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IReadFile() HEADER_EMPTY_BODY // slot +0x00 0x29130
    virtual int read(void *, unsigned int) = 0; // slot +0x0C
    virtual bool readAsync(void *, unsigned int, void (*)(int, int, glitch::io::IReadFile *, void *), void *) = 0; // slot +0x10
    virtual bool readAsync(void *, unsigned int, long, void (*)(int, int, glitch::io::IReadFile *, void *), void *) = 0; // slot +0x14
    virtual bool seek(long, bool = false) = 0; // slot +0x18
    virtual glitch::io::IReadFile *clone(bool) const = 0; // slot +0x1C
    virtual long getSize() const = 0; // slot +0x20
    virtual long getPos() const = 0; // slot +0x24
    virtual const char *getFileName() const = 0; // slot +0x28
    virtual char *getFullPath() const = 0; // slot +0x2C
    HEADER_INLINE virtual void *getBuffer(long *); // slot +0x30 0x290e6
    HEADER_INLINE virtual int getExternalBuffer(const char *, long *); // slot +0x34 0x290ee
    HEADER_INLINE virtual bool isAllInMemory() const; // slot +0x38 0x290f6

    bool m_unk_8; // +0x8
    char pad_9[3]; // +0x9
};
}}
SIZE_IS(glitch::io::IReadFile, 0xC); // estimated
AT(glitch::io::IReadFile, m_unk_8, 0x8);
