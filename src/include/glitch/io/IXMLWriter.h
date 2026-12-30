#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x8 (never allocated alone)
struct IXMLWriter : glitch::IReferenceCounted {
    virtual ~IXMLWriter() {} // slot +0x00
    virtual void writeXMLHeader() = 0; // slot +0x0C
    virtual void writeElement(const wchar_t *, bool = false, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0, const wchar_t * = 0) = 0; // slot +0x10
    virtual void writeElement(const wchar_t *, bool, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > &, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > &) = 0; // slot +0x14
    virtual void writeComment(const wchar_t *) = 0; // slot +0x18
    virtual void writeClosingTag(const wchar_t *) = 0; // slot +0x1C
    virtual void writeText(const wchar_t *) = 0; // slot +0x20
    virtual void writeLineBreak() = 0; // slot +0x24
};
}}
SIZE_IS(glitch::io::IXMLWriter, 0x8); // estimated
