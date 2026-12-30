#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size about 0x10 (never allocated alone)
struct CXMLAttributesWriter {
    virtual ~CXMLAttributesWriter(); // slot +0x00 0x32d7f2
    virtual bool write(glitch::io::IAttributes *); // slot +0x08 0x32dd82

    CXMLAttributesWriter(glitch::io::IXMLWriter *, bool, const wchar_t *); // 0x32d814
    void writeGroup(glitch::io::IAttributes *); // 0x32d838

    glitch::io::IXMLWriter *m_ixmlWriter; // +0x4
    bool m_unk_8; // +0x8
    const wchar_t *m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::io::CXMLAttributesWriter, 0x10); // estimated
AT(glitch::io::CXMLAttributesWriter, m_ixmlWriter, 0x4);
AT(glitch::io::CXMLAttributesWriter, m_unk_C, 0xC);
