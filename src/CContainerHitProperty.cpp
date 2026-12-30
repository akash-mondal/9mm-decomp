#pragma clang optimize off
#include "game/CContainerHitProperty.h"
#include "game/CMemoryStream.h"
#pragma clang optimize on

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

#pragma clang optimize off

CContainerHitProperty::CContainerHitProperty()
{
}

#pragma clang optimize on
CContainerHitProperty::CContainerHitProperty(const CContainerHitProperty &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8)
{}
#pragma clang optimize off

__attribute__((noinline, optnone))
CContainerHitProperty::~CContainerHitProperty()
{
}

void CContainerHitProperty::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();
    stream->ReadString(m_unk_4);
    stream->ReadString(m_unk_8);
}

CContainerHitProperty &CContainerHitProperty::operator=(const CContainerHitProperty &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4.assign(other.m_unk_4);
    m_unk_8.assign(other.m_unk_8);
    return *this;
}

#pragma clang optimize on
