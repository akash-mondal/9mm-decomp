#include "game/CContainerTrackAnimatedSoundEvent.h"
#include "game/CMemoryStream.h"

extern "C" void CopyStringC2(
    glitch::core::stringc*, const glitch::core::stringc*);
#pragma redefine_extname CopyStringC2 __ZNSbIcSt11char_traitsIcEN6glitch4core10SAllocatorIcLNS1_6memory13E_MEMORY_HINTE0EEEEC2ERKS7_

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

CContainerTrackAnimatedSoundEvent::CContainerTrackAnimatedSoundEvent()
{
}

CContainerTrackAnimatedSoundEvent::CContainerTrackAnimatedSoundEvent(
    const CContainerTrackAnimatedSoundEvent& other)
{
    CopyStringC2(&m_unk_0, &other.m_unk_0);
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    CopyStringC2(&m_unk_C, &other.m_unk_C);
    m_unk_10 = other.m_unk_10;
}

__attribute__((noinline, optnone))
CContainerTrackAnimatedSoundEvent::~CContainerTrackAnimatedSoundEvent()
{
}

CContainerTrackAnimatedSoundEvent& CContainerTrackAnimatedSoundEvent::operator=(
    const CContainerTrackAnimatedSoundEvent& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    return *this;
}

void CContainerTrackAnimatedSoundEvent::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    stream->ReadString(m_unk_C);
    m_unk_10 = stream->ReadChar() != 0;
}
