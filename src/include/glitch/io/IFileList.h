#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0xC (never allocated alone)
struct IFileList : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IFileList(); // slot +0x00 0x328244
    virtual unsigned int getFileCount() const = 0; // slot +0x0C
    virtual const char *getFileName(unsigned int) const = 0; // slot +0x10
    virtual const char *getFullFileName(unsigned int) = 0; // slot +0x14
    virtual bool isDirectory(unsigned int) const = 0; // slot +0x18

    glitch::core::stringc m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::io::IFileList, 0xC); // estimated
AT(glitch::io::IFileList, m_unk_8, 0x8);
