#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "std.h"

extern "C" void fn_00443d14(
    glitch::core::stringc*, const glitch::core::stringc&);

template <>
inline
glitch::core::stringc::basic_string(const glitch::core::stringc& other)
    : _M_dataplus(this->_M_data(), other.get_allocator())
{
    fn_00443d14(this, other);
}

#include "game/CContainerHitProperty.h"
#include "game/CMemoryStream.h"



CContainerHitProperty::CContainerHitProperty()
{
}

CContainerHitProperty::CContainerHitProperty(const CContainerHitProperty &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8)
{}

DEFINED_IN_HEADER(CContainerHitProperty::~CContainerHitProperty() throw()
{
})

void CContainerHitProperty::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();
    stream->ReadString(m_unk_4);
    stream->ReadString(m_unk_8);
}

