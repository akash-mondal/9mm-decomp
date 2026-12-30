#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x10
struct CBoolAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CBoolAttribute(); // slot +0x00 0x3269f8
    HEADER_INLINE virtual int getInt(); // slot +0x0C 0x3218e0
    HEADER_INLINE virtual float getFloat(); // slot +0x10 0x3218ec
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x3252c8
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x321900
    HEADER_INLINE virtual void setInt(int); // slot +0x88 0x32190c
    HEADER_INLINE virtual void setFloat(float); // slot +0x8C 0x32191e
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x322898
    HEADER_INLINE virtual void setBool(bool); // slot +0xA4 0x32193e
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x32194c
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321956

    HEADER_INLINE CBoolAttribute(const char *, bool, bool); // 0x3262b4
};
}}
SIZE_IS(glitch::io::CBoolAttribute, 0x10);
