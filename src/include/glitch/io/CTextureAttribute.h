#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x18
struct CTextureAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CTextureAttribute(); // slot +0x00 0x326c5a
    HEADER_INLINE virtual glitch::core::stringc getString(); // slot +0x1C 0x32284e
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x327ac0
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x321de0
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(); // slot +0x78 0x321df6
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x3276da
    HEADER_INLINE virtual void setTexture(const boost::intrusive_ptr<glitch::video::ITexture> &); // slot +0xFC 0x324ee4
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321d50
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321d5a
    HEADER_INLINE virtual void getString(char *); // slot +0x10C 0x3277c6

    HEADER_INLINE CTextureAttribute(const char *, const boost::intrusive_ptr<glitch::video::ITexture> &, glitch::video::IVideoDriver *, bool); // 0x3254bc

    boost::intrusive_ptr<glitch::video::ITexture> m_texture; // +0x10
    glitch::video::IVideoDriver *m_videoDriver; // +0x14
};
}}
SIZE_IS(glitch::io::CTextureAttribute, 0x18);
AT(glitch::io::CTextureAttribute, m_texture, 0x10);
AT(glitch::io::CTextureAttribute, m_videoDriver, 0x14);
