#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x18
struct CStringAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CStringAttribute(); // slot +0x00 0x3271ca
    HEADER_INLINE virtual int getInt(); // slot +0x0C 0x32748a
    HEADER_INLINE virtual float getFloat(); // slot +0x10 0x327bfa
    HEADER_INLINE virtual glitch::core::stringc getString(); // slot +0x1C 0x324fa8
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x325236
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x327b7c
    HEADER_INLINE virtual void getBinary(void *, int); // slot +0x2C 0x324650
    HEADER_INLINE virtual void setInt(int); // slot +0x88 0x327a04
    HEADER_INLINE virtual void setFloat(float); // slot +0x8C 0x3278ba
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x32634c
    HEADER_INLINE virtual void setString(const wchar_t *); // slot +0x94 0x327262
    HEADER_INLINE virtual void setBinary(void *, int); // slot +0xA8 0x325532
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321d28
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321d32

    HEADER_INLINE CStringAttribute(const char *, void *, int, bool); // 0x3255be
    HEADER_INLINE CStringAttribute(const char *, const char *, bool); // 0x3263b4
    HEADER_INLINE CStringAttribute(const char *, const wchar_t *, bool); // 0x3272ca

    // inlined everywhere in the original (from Irrlicht 1.5)
    FORCE_INLINE static int getByteFromHex(char h)
    {
        if (h >= '0' && h <='9')
            return h-'0';

        if (h >= 'a' && h <='f')
            return h-'a' + 10;

        return 0;
        }
    FORCE_INLINE static void getHexStrFromByte(char byte, char *out)
    {
        int b = (byte & 0xf0) >> 4;

        for (int i=0; i<2; ++i)
        {
            if (b >=0 && b <= 9)
            out[i] = b+'0';
            if (b >=10 && b <= 15)
            out[i] = (b-10)+'a';

            b = byte & 0x0f;
        }
        }

    glitch::core::stringc m_unk_10; // +0x10
    glitch::core::stringw m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::io::CStringAttribute, 0x18);
AT(glitch::io::CStringAttribute, m_unk_10, 0x10);
AT(glitch::io::CStringAttribute, m_unk_14, 0x14);
