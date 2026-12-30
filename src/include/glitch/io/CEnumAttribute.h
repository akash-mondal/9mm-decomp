#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x20
struct CEnumAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CEnumAttribute(); // slot +0x00 0x326aa4
    HEADER_INLINE virtual int getInt(); // slot +0x0C 0x3247c8
    HEADER_INLINE virtual float getFloat(); // slot +0x10 0x321cbe
    HEADER_INLINE virtual glitch::core::stringc getString(); // slot +0x1C 0x324f82
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x32208e
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x321cde
    HEADER_INLINE virtual const char *getEnum(); // slot +0x80 0x322d2a
    HEADER_INLINE virtual void setInt(int); // slot +0x88 0x3253c0
    HEADER_INLINE virtual void setFloat(float); // slot +0x8C 0x321cfa
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x326300
    HEADER_INLINE virtual void setEnum(const char *, const char *const *); // slot +0xF8 0x327c72
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321d14
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321d1e

    HEADER_INLINE CEnumAttribute(const char *, const char *, const char *const *, bool); // 0x327d02

    glitch::core::stringc m_enum; // +0x10
    std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::io::CEnumAttribute, 0x20);
AT(glitch::io::CEnumAttribute, m_enum, 0x10);
AT(glitch::io::CEnumAttribute, m_unk_14, 0x14);
