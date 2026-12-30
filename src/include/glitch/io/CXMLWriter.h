#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/io/IXMLWriter.h"

namespace glitch { namespace io {
// size 0x14
struct CXMLWriter : glitch::io::IXMLWriter {
    virtual ~CXMLWriter(); // slot +0x00 0x33174a
    virtual void writeXMLHeader(); // slot +0x0C 0x3316ac
    virtual void writeElement(const wchar_t *, bool = false, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0); // slot +0x10 0x331560
    virtual void writeElement(const wchar_t *, bool, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > &, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > &); // slot +0x14 0x331772
    virtual void writeComment(const wchar_t *); // slot +0x18 0x331348
    virtual void writeClosingTag(const wchar_t *); // slot +0x1C 0x3313d6
    virtual void writeText(const wchar_t *); // slot +0x20 0x33189e
    virtual void writeLineBreak(); // slot +0x24 0x3313ac

    CXMLWriter(glitch::io::IWriteFile *); // 0x331950
    void writeAttribute(const wchar_t *, const wchar_t *); // 0x33149c

    glitch::io::CMemoryWriteFile *m_memoryWriteFile; // +0x8
    int m_unk_C; // +0xC
    bool m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::io::CXMLWriter, 0x14);
AT(glitch::io::CXMLWriter, m_memoryWriteFile, 0x8);
AT(glitch::io::CXMLWriter, m_unk_10, 0x10);
