#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/irrEnums.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IIrrXMLReader.h"
#include "glitch/io/IFileReadCallBack.h"

namespace glitch { namespace io {
// size 0x48, from glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted>
template<typename T0, typename T1> struct CXMLReaderImpl : glitch::io::IIrrXMLReader<T0, T1> {
    struct SAttribute;
    // size about 0x8 (never allocated alone), from glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted>::SAttribute
    struct SAttribute {
        std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > m_unk_0; // +0x0
        std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > m_unk_4; // +0x4
    };
    virtual ~CXMLReaderImpl(); // slot +0x00
    virtual bool read(); // slot +0x0C 0x32fb82
    virtual bool readToNextElement(); // slot +0x10 0x32e144
    virtual glitch::io::EXML_NODE getNodeType() const; // slot +0x14 0x32e172
    virtual unsigned int getAttributeCount() const; // slot +0x18 0x32e1e6
    virtual const T0 *getAttributeName(int) const; // slot +0x1C 0x32e99c
    virtual const T0 *getAttributeValue(int) const; // slot +0x20 0x32e978
    virtual const T0 *getAttributeValue(const T0 *) const; // slot +0x24 0x32f438
    virtual const T0 *getAttributeValueSafe(const T0 *) const; // slot +0x28 0x32f40c
    virtual int getAttributeValueAsInt(const T0 *) const; // slot +0x2C 0x32e17e
    virtual int getAttributeValueAsInt(int) const; // slot +0x30 0x32e1a0
    virtual float getAttributeValueAsFloat(const T0 *) const; // slot +0x34 0x3311bc
    virtual float getAttributeValueAsFloat(int) const; // slot +0x38 0x33114c
    virtual const T0 *getNodeName() const; // slot +0x3C 0x32e912
    virtual const T0 *getNodeData() const; // slot +0x40 0x32e906
    virtual bool isEmptyElement() const; // slot +0x44 0x32e1c2
    virtual glitch::io::ETEXT_FORMAT getSourceFormat() const; // slot +0x48 0x32e1ce
    virtual glitch::io::ETEXT_FORMAT getParserFormat() const; // slot +0x4C 0x32e1da

    CXMLReaderImpl(glitch::io::IFileReadCallBack *, bool); // 0x32ff0a
    bool equalsn(const T0 *, const T0 *, int); // 0x32e1f8
    bool readFile(glitch::io::IFileReadCallBack *); // 0x32e6d8
    std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > replaceSpecialCharacters(std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > &); // 0x32ee42
    void parseComment(); // 0x32f150
    bool parseCDATA(); // 0x32f1ec
    bool setText(T0 *, T0 *); // 0x32f2ca
    const typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute *getAttributeByName(const T0 *) const; // 0x32f38a
    void parseClosingXMLElement(); // 0x32f766
    void parseOpeningXMLElement(); // 0x32f808
    bool parseCurrentNode(); // 0x32fad0
    void createSpecialCharacterList(); // 0x32fdce
    template<typename M0> void convertTextData(M0 *, char *, int); // 0x32e03a

    T0 *m_unk_8; // +0x8, the data block of the text file
    T0 *m_unk_C; // +0xC, current point of the parser
    T0 *m_unk_10; // +0x10, start of the text
    unsigned int m_unk_14; // +0x14, size of the text in characters
    glitch::io::EXML_NODE m_nodeType; // +0x18
    glitch::io::ETEXT_FORMAT m_sourceFormat; // +0x1C
    glitch::io::ETEXT_FORMAT m_parserFormat; // +0x20
    std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > m_nodeName; // +0x24
    std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > m_unk_28; // +0x28, the empty string
    bool m_isEmptyElement; // +0x2C
    char pad_2D[3]; // +0x2D
    std::vector<std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> >, glitch::core::SAllocator<std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > > > m_unk_30; // +0x30
    std::vector<typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute, glitch::core::SAllocator<typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute> > m_unk_3C; // +0x3C
};
}}
