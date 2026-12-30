#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x14
struct CIntAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CIntAttribute(); // slot +0x00 0x326a3e
    HEADER_INLINE virtual int getInt(); // slot +0x0C 0x321960
    HEADER_INLINE virtual float getFloat(); // slot +0x10 0x32196c
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x325304
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x321984
    HEADER_INLINE virtual void setInt(int); // slot +0x88 0x321998
    HEADER_INLINE virtual void setFloat(float); // slot +0x8C 0x3219a6
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x32287e
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x3219b6
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x3219be

    HEADER_INLINE CIntAttribute(const char *, int, bool); // 0x326272

    int m_int; // +0x10
};
}}
SIZE_IS(glitch::io::CIntAttribute, 0x14);
AT(glitch::io::CIntAttribute, m_int, 0x10);
