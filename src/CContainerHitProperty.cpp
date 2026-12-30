#pragma clang optimize off
#include "game/CContainerHitProperty.h"
#include "game/CMemoryStream.h"
#pragma clang optimize on

extern "C" void CopyString(glitch::core::stringc *, const glitch::core::stringc *);
#pragma redefine_extname CopyString __ZNSbIcSt11char_traitsIcEN6glitch4core10SAllocatorIcLNS1_6memory13E_MEMORY_HINTE0EEEEC2ERKS7_

template <>
std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::basic_string(
    const std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> > &other)
    : basic_string()
{
    CopyString(this, &other);
}

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

#pragma clang optimize off

CContainerHitProperty::CContainerHitProperty()
{
}

__attribute__((noinline, optnone))
CContainerHitProperty::CContainerHitProperty(const CContainerHitProperty &other)
    : m_unk_0(other.m_unk_0)
    , m_unk_4(other.m_unk_4)
    , m_unk_8(other.m_unk_8)
{
}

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
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    return *this;
}

#pragma clang optimize on
