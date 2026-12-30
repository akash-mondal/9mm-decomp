#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"

extern "C" void CopyStringC1(
    glitch::core::stringc*, const glitch::core::stringc*);
#pragma redefine_extname CopyStringC1 __ZNSbIcSt11char_traitsIcEN6glitch4core10SAllocatorIcLNS1_6memory13E_MEMORY_HINTE0EEEEC1ERKS7_

extern "C" void CopyStringC2(
    glitch::core::stringc*, const glitch::core::stringc*);
#pragma redefine_extname CopyStringC2 __ZNSbIcSt11char_traitsIcEN6glitch4core10SAllocatorIcLNS1_6memory13E_MEMORY_HINTE0EEEEC2ERKS7_

extern "C" void CopyStringC1(
    glitch::core::stringc* dest, const glitch::core::stringc* src)
{
    CopyStringC2(dest, src);
}

template <>
std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::basic_string(
    const std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> >&)
    __attribute__((noinline));

#include "game/CContainerSoundsFront.h"
#include "game/CMemoryStream.h"

CContainerSoundsFront::CContainerSoundsFront()
    : m_unk_0()
    , m_unk_4()
{
}

void CContainerSoundsFront::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    stream->ReadString(m_unk_4);
}

CContainerSoundsFront &CContainerSoundsFront::operator=(const CContainerSoundsFront &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

CContainerSoundsFront::CContainerSoundsFront(const CContainerSoundsFront &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerSoundsFront::~CContainerSoundsFront()
{
}
