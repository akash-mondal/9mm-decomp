#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x18
struct CStringAttribute : glitch::io::IAttribute {
    virtual ~CStringAttribute(); // slot +0x00 0x3271ca
    virtual int getInt(); // slot +0x0C 0x32748a
    virtual float getFloat(); // slot +0x10 0x327bfa
    virtual glitch::core::stringc getString(); // slot +0x1C 0x324fa8
    virtual glitch::core::stringw getStringW(); // slot +0x20 0x325236
    virtual bool getBool(); // slot +0x28 0x327b7c
    virtual void getBinary(void *, int); // slot +0x2C 0x324650
    virtual void setInt(int); // slot +0x88 0x327a04
    virtual void setFloat(float); // slot +0x8C 0x3278ba
    virtual void setString(const char *); // slot +0x90 0x32634c
    virtual void setString(const wchar_t *); // slot +0x94 0x327262
    virtual void setBinary(void *, int); // slot +0xA8 0x325532
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321d28
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321d32

    CStringAttribute(const char *, void *, int, bool); // 0x3255be
    CStringAttribute(const char *, const char *, bool); // 0x3263b4
    CStringAttribute(const char *, const wchar_t *, bool); // 0x3272ca

    glitch::core::stringc m_unk_10; // +0x10
    glitch::core::stringw m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::io::CStringAttribute, 0x18);
AT(glitch::io::CStringAttribute, m_unk_10, 0x10);
AT(glitch::io::CStringAttribute, m_unk_14, 0x14);
