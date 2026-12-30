#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/irrEnums.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
enum EXML_NODE { EXN_NONE, EXN_ELEMENT, EXN_ELEMENT_END, EXN_TEXT, EXN_COMMENT, EXN_CDATA, EXN_UNKNOWN };
enum ETEXT_FORMAT { ETF_ASCII, ETF_UTF8, ETF_UTF16_BE, ETF_UTF16_LE, ETF_UTF32_BE, ETF_UTF32_LE };
// size about 0x8 (never allocated alone), from glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted>
template<typename T0, typename T1> struct IIrrXMLReader : T1 {
    HEADER_IMPLICIT(virtual ~IIrrXMLReader();) // slot +0x00
    virtual bool read() = 0; // slot +0x0C
    virtual bool readToNextElement() = 0; // slot +0x10
    virtual glitch::io::EXML_NODE getNodeType() const = 0; // slot +0x14
    virtual unsigned int getAttributeCount() const = 0; // slot +0x18
    virtual const T0 *getAttributeName(int) const = 0; // slot +0x1C
    virtual const T0 *getAttributeValue(int) const = 0; // slot +0x20
    virtual const T0 *getAttributeValue(const T0 *) const = 0; // slot +0x24
    virtual const T0 *getAttributeValueSafe(const T0 *) const = 0; // slot +0x28
    virtual int getAttributeValueAsInt(const T0 *) const = 0; // slot +0x2C
    virtual int getAttributeValueAsInt(int) const = 0; // slot +0x30
    virtual float getAttributeValueAsFloat(const T0 *) const = 0; // slot +0x34
    virtual float getAttributeValueAsFloat(int) const = 0; // slot +0x38
    virtual const T0 *getNodeName() const = 0; // slot +0x3C
    virtual const T0 *getNodeData() const = 0; // slot +0x40
    virtual bool isEmptyElement() const = 0; // slot +0x44
    virtual glitch::io::ETEXT_FORMAT getSourceFormat() const = 0; // slot +0x48
    virtual glitch::io::ETEXT_FORMAT getParserFormat() const = 0; // slot +0x4C
};
}}
