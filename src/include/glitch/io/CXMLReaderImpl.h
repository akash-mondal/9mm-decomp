#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/irrEnums.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IIrrXMLReader.h"

namespace glitch { namespace io {
// size 0x48, from glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted>
template<typename T0, typename T1> struct CXMLReaderImpl : glitch::io::IIrrXMLReader<T0, T1> {
    struct SAttribute;
    // size about 0x8 (never allocated alone), from glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted>::SAttribute
    struct SAttribute {
        HEADER_INLINE SAttribute(const typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute &); // 0x32e80a
        HEADER_IMPLICIT(~SAttribute();)
        HEADER_INLINE typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute &operator=(const typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute &); // 0x32ea1c

        std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > m_unk_0; // +0x0 name
        std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > m_unk_4; // +0x4
    };
    virtual ~CXMLReaderImpl(); // slot +0x00
    HEADER_INLINE virtual T0 read(); // slot +0x0C 0x32fb82
    HEADER_INLINE virtual int readToNextElement(); // slot +0x10 0x32e144
    HEADER_INLINE virtual glitch::io::EXML_NODE getNodeType() const; // slot +0x14 0x32e172
    HEADER_INLINE virtual int getAttributeCount() const; // slot +0x18 0x32e1e6
    HEADER_INLINE virtual int getAttributeName(int) const; // slot +0x1C 0x32e99c
    HEADER_INLINE virtual T0 *getAttributeValue(int) const; // slot +0x20 0x32e978
    HEADER_INLINE virtual T0 *getAttributeValue(const T0 *) const; // slot +0x24 0x32f438
    HEADER_INLINE virtual T0 *getAttributeValueSafe(const T0 *) const; // slot +0x28 0x32f40c
    HEADER_INLINE virtual int getAttributeValueAsInt(const T0 *) const; // slot +0x2C 0x32e17e
    HEADER_INLINE virtual int getAttributeValueAsInt(int) const; // slot +0x30 0x32e1a0
    HEADER_INLINE virtual float getAttributeValueAsFloat(const T0 *) const; // slot +0x34 0x3311bc
    HEADER_INLINE virtual float getAttributeValueAsFloat(int) const; // slot +0x38 0x33114c
    HEADER_INLINE virtual T0 *getNodeName() const; // slot +0x3C 0x32e912
    HEADER_INLINE virtual T0 *getNodeData() const; // slot +0x40 0x32e906
    HEADER_INLINE virtual bool isEmptyElement() const; // slot +0x44 0x32e1c2
    HEADER_INLINE virtual unsigned int getSourceFormat() const; // slot +0x48 0x32e1ce
    HEADER_INLINE virtual unsigned int getParserFormat() const; // slot +0x4C 0x32e1da

    HEADER_INLINE CXMLReaderImpl(glitch::io::IFileReadCallBack *, bool); // 0x32ff0a
    HEADER_INLINE bool equalsn(const T0 *, const T0 *, int); // 0x32e1f8
    HEADER_INLINE bool readFile(glitch::io::IFileReadCallBack *); // 0x32e6d8
    HEADER_INLINE std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > replaceSpecialCharacters(std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > &); // 0x32ee42
    HEADER_INLINE void parseComment(); // 0x32f150
    HEADER_INLINE bool parseCDATA(); // 0x32f1ec
    HEADER_INLINE bool setText(T0 *, T0 *); // 0x32f2ca
    HEADER_INLINE typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute *getAttributeByName(const T0 *) const; // 0x32f38a
    HEADER_INLINE void parseClosingXMLElement(); // 0x32f766
    HEADER_INLINE void parseOpeningXMLElement(); // 0x32f808
    HEADER_INLINE T0 parseCurrentNode(); // 0x32fad0
    HEADER_INLINE void createSpecialCharacterList(); // 0x32fdce
    template<typename M0> void convertTextData(M0 *, char *, int); // 0x32e03a

    std::vector<std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> >, glitch::core::SAllocator<std::basic_string<T0, std::char_traits<T0>, glitch::core::SAllocator<T0> > > > m_unk_30; // +0x30
    std::vector<typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute, glitch::core::SAllocator<typename glitch::io::CXMLReaderImpl<T0, T1>::SAttribute> > m_unk_3C; // +0x3C
};
}}
