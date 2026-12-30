#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IIrrXMLReader.h"

namespace glitch { namespace io {
// size 0x48, from glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted>
template<typename T0, typename T1> struct CXMLReaderImpl : glitch::io::IIrrXMLReader<T0, T1> {
    struct SAttribute;
    // size about 0x8 (never allocated alone), from glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted>::SAttribute
    struct SAttribute {
        SAttribute(const typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute &); // 0x32e80a
        ~SAttribute();
        typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute &operator=(const typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute &); // 0x32ea1c

        int m_unk_0; // +0x0
        std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > m_unk_4; // +0x4
    };
    virtual ~CXMLReaderImpl(); // slot +0x00
    virtual T0 read(); // slot +0x0C 0x32fb82
    virtual int readToNextElement(); // slot +0x10 0x32e144
    virtual int getNodeType() const; // slot +0x14 0x32e172
    virtual int getAttributeCount() const; // slot +0x18 0x32e1e6
    virtual int getAttributeName(int) const; // slot +0x1C 0x32e99c
    virtual T0 *getAttributeValue(int) const; // slot +0x20 0x32e978
    virtual T0 *getAttributeValue(const T0 *) const; // slot +0x24 0x32f438
    virtual T0 *getAttributeValueSafe(const T0 *) const; // slot +0x28 0x32f40c
    virtual int getAttributeValueAsInt(const T0 *) const; // slot +0x2C 0x32e17e
    virtual int getAttributeValueAsInt(int) const; // slot +0x30 0x32e1a0
    virtual float getAttributeValueAsFloat(const T0 *) const; // slot +0x34 0x3311bc
    virtual float getAttributeValueAsFloat(int) const; // slot +0x38 0x33114c
    virtual T0 *getNodeName() const; // slot +0x3C 0x32e912
    virtual T0 *getNodeData() const; // slot +0x40 0x32e906
    virtual bool isEmptyElement() const; // slot +0x44 0x32e1c2
    virtual unsigned int getSourceFormat() const; // slot +0x48 0x32e1ce
    virtual unsigned int getParserFormat() const; // slot +0x4C 0x32e1da

    CXMLReaderImpl(glitch::io::IFileReadCallBack *, bool); // 0x32ff0a
    bool equalsn(const T0 *, const T0 *, int); // 0x32e1f8
    bool readFile(glitch::io::IFileReadCallBack *); // 0x32e6d8
    std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > replaceSpecialCharacters(std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > &); // 0x32ee42
    void parseComment(); // 0x32f150
    bool parseCDATA(); // 0x32f1ec
    bool setText(T0 *, T0 *); // 0x32f2ca
    typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute *getAttributeByName(const T0 *) const; // 0x32f38a
    void parseClosingXMLElement(); // 0x32f766
    void parseOpeningXMLElement(); // 0x32f808
    T0 parseCurrentNode(); // 0x32fad0
    void createSpecialCharacterList(); // 0x32fdce
    template<typename M0> void convertTextData(M0 *, char *, int); // 0x32e03a
    template<typename M0> void convertTextData(M0 *, T0 *, int); // 0x32e33e

    std::vector<std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> >, glitch::core::SAllocator<std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > > > m_unk_30; // +0x30
    std::vector<typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute, glitch::core::SAllocator<typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute> > m_unk_3C; // +0x3C
};
}}
