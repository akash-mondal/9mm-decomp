#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size 0x1C
struct CStringWArrayAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CStringWArrayAttribute(); // slot +0x00 0x326b1c
    HEADER_INLINE virtual std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > getArray(); // slot +0x24 0x325210
    HEADER_INLINE virtual void setArray(std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >); // slot +0x98 0x3266dc
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321d7e
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321d88

    HEADER_INLINE CStringWArrayAttribute(const char *, std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >, bool); // 0x3266ee

    std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::io::CStringWArrayAttribute, 0x1C);
AT(glitch::io::CStringWArrayAttribute, m_unk_10, 0x10);
