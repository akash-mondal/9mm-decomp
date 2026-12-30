#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size about 0x10 (never allocated alone)
struct CXMLAttributesReader {
    virtual ~CXMLAttributesReader(); // slot +0x00 0x32d092
    virtual bool read(glitch::io::IAttributes *); // slot +0x08 0x32d606

    CXMLAttributesReader(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *, bool, const wchar_t *); // 0x32d0b4
    void readAttributeFromXML(glitch::io::IAttributes *); // 0x32d0d8

    glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    const wchar_t *m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::io::CXMLAttributesReader, 0x10); // estimated
AT(glitch::io::CXMLAttributesReader, m_unk_4, 0x4);
AT(glitch::io::CXMLAttributesReader, m_unk_C, 0xC);
