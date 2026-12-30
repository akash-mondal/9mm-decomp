#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"
#include "glitch/video/SColorf.h"

namespace glitch { namespace io {
// size 0x30
struct CColorfAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CColorfAttribute(const char *name, glitch::video::SColorf value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CColorfAttribute(); // slot +0x00 0x326d36
    HEADER_INLINE virtual int getInt(); // slot +0x0C 0x321b02
    HEADER_INLINE virtual float getFloat(); // slot +0x10 0x323f5a
    HEADER_INLINE virtual void setInt(int); // slot +0x88 0x3228fe
    HEADER_INLINE virtual void setFloat(float); // slot +0x8C 0x321b36
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321b50
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321b5a
};
}}
SIZE_IS(glitch::io::CColorfAttribute, 0x30);
