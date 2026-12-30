#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size 0x8
struct CIrrXMLFileReadCallBack {
    HEADER_INLINE virtual ~CIrrXMLFileReadCallBack(); // slot +0x00 0x32e2bc
    HEADER_INLINE virtual void read(void *, int); // slot +0x08 0x32e012
    HEADER_INLINE virtual void getSize() const; // slot +0x0C 0x32e026

    glitch::io::IReadFile *m_readFile; // +0x4
};
}}
SIZE_IS(glitch::io::CIrrXMLFileReadCallBack, 0x8);
AT(glitch::io::CIrrXMLFileReadCallBack, m_readFile, 0x4);
