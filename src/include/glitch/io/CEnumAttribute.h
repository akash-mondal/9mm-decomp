#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x20
struct CEnumAttribute : glitch::io::IAttribute {
    virtual ~CEnumAttribute(); // slot +0x00 0x326aa4
    virtual int getInt(); // slot +0x0C 0x3247c8
    virtual float getFloat(); // slot +0x10 0x321cbe
    virtual glitch::core::stringc getString(); // slot +0x1C 0x324f82
    virtual glitch::core::stringw getStringW(); // slot +0x20 0x32208e
    virtual bool getBool(); // slot +0x28 0x321cde
    virtual const char *getEnum(); // slot +0x80 0x322d2a
    virtual void setInt(int); // slot +0x88 0x3253c0
    virtual void setFloat(float); // slot +0x8C 0x321cfa
    virtual void setString(const char *); // slot +0x90 0x326300
    virtual void setEnum(const char *, const char *const *); // slot +0xF8 0x327c72
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321d14
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321d1e

    CEnumAttribute(const char *, const char *, const char *const *, bool); // 0x327d02

    glitch::core::stringc m_enum; // +0x10
    std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::io::CEnumAttribute, 0x20);
AT(glitch::io::CEnumAttribute, m_enum, 0x10);
AT(glitch::io::CEnumAttribute, m_unk_14, 0x14);
