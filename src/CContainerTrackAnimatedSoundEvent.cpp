#include "game/CContainerTrackAnimatedSoundEvent.h"
#include "game/CMemoryStream.h"

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

CContainerTrackAnimatedSoundEvent::CContainerTrackAnimatedSoundEvent()
{
}

__attribute__((noinline))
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
