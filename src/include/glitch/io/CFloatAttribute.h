#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x14
struct CFloatAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CFloatAttribute(); // slot +0x00 0x326a84
    HEADER_INLINE virtual int getInt(); // slot +0x0C 0x3219c8
    HEADER_INLINE virtual float getFloat(); // slot +0x10 0x3219d6
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x326502
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x3219e2
    HEADER_INLINE virtual void setInt(int); // slot +0x88 0x3219fc
    HEADER_INLINE virtual void setFloat(float); // slot +0x8C 0x321a0e
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x3227ee
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321a1c
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321a26

    HEADER_INLINE CFloatAttribute(const char *, float, bool); // 0x326230

    float m_float; // +0x10
};
}}
SIZE_IS(glitch::io::CFloatAttribute, 0x14);
AT(glitch::io::CFloatAttribute, m_float, 0x10);
