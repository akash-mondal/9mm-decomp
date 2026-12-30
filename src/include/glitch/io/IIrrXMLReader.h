#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/irrEnums.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size about 0x30 (never allocated alone), from glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted>
template<typename T0, typename T1> struct IIrrXMLReader : T1 {
    virtual ~IIrrXMLReader(); // slot +0x00
    virtual T0 read() = 0; // slot +0x0C
    virtual int readToNextElement() = 0; // slot +0x10
    virtual glitch::io::EXML_NODE getNodeType() const = 0; // slot +0x14
    virtual int getAttributeCount() const = 0; // slot +0x18
    virtual int getAttributeName(int) const = 0; // slot +0x1C
    virtual T0 *getAttributeValue(int) const = 0; // slot +0x20
    virtual T0 *getAttributeValue(const T0 *) const = 0; // slot +0x24
    virtual T0 *getAttributeValueSafe(const T0 *) const = 0; // slot +0x28
    virtual int getAttributeValueAsInt(const T0 *) const = 0; // slot +0x2C
    virtual int getAttributeValueAsInt(int) const = 0; // slot +0x30
    virtual float getAttributeValueAsFloat(const T0 *) const = 0; // slot +0x34
    virtual float getAttributeValueAsFloat(int) const = 0; // slot +0x38
    virtual T0 *getNodeName() const = 0; // slot +0x3C
    virtual T0 *getNodeData() const = 0; // slot +0x40
    virtual bool isEmptyElement() const = 0; // slot +0x44
    virtual unsigned int getSourceFormat() const = 0; // slot +0x48
    virtual unsigned int getParserFormat() const = 0; // slot +0x4C

    glitch::core::stringw *m_unk_8; // +0x8
    glitch::video::CVertexStreams *m_vertexStreams; // +0xC
    glitch::core::stringw *m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_nodeType; // +0x18
    unsigned int m_sourceFormat; // +0x1C
    unsigned int m_parserFormat; // +0x20
    std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > m_nodeName; // +0x24
    int m_unk_28; // +0x28
    bool m_isEmptyElement; // +0x2C
    char pad_2D[3]; // +0x2D
};
}}
