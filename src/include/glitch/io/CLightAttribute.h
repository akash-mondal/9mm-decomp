#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x18
struct CLightAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CLightAttribute(); // slot +0x00 0x326bd4
    HEADER_INLINE virtual glitch::core::stringc getString(); // slot +0x1C 0x325394
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x326312
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x321fbe
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::CLight> getLight(); // slot +0x7C 0x323fb4
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x321d64
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321d6a
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321d74
    HEADER_INLINE virtual void getString(char *); // slot +0x10C 0x323ea8
    HEADER_INLINE virtual void setLight(const boost::intrusive_ptr<glitch::video::CLight> &); // slot +0x110 0x324e64

    HEADER_INLINE CLightAttribute(const char *, const boost::intrusive_ptr<glitch::video::CLight> &, glitch::video::IVideoDriver *, bool); // 0x325446

    boost::intrusive_ptr<glitch::video::CLight> m_light; // +0x10
    glitch::video::IVideoDriver *m_videoDriver; // +0x14
};
}}
SIZE_IS(glitch::io::CLightAttribute, 0x18);
AT(glitch::io::CLightAttribute, m_light, 0x10);
AT(glitch::io::CLightAttribute, m_videoDriver, 0x14);
