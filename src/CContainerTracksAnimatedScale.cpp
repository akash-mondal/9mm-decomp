#pragma clang optimize off
#include "game/CContainerTracksAnimatedScale.h"
#include "game/CContainerTrackAnimatedScaleEvent.h"
#include "game/CMemoryStream.h"
#pragma clang optimize on

template <>
std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::basic_string(
    const std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> >&)
    __attribute__((noinline));

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

template <>
std::vector<CContainerTrackAnimatedScaleEvent>::vector(
    const std::vector<CContainerTrackAnimatedScaleEvent>&)
    __attribute__((noinline));

CContainerTracksAnimatedScale::CContainerTracksAnimatedScale()
{
}

CContainerTracksAnimatedScale::CContainerTracksAnimatedScale(
    const CContainerTracksAnimatedScale& other)
    : m_unk_0(other.m_unk_0)
{
}

CContainerTracksAnimatedScale::~CContainerTracksAnimatedScale()
{
}

CContainerTracksAnimatedScale& CContainerTracksAnimatedScale::operator=(
    const CContainerTracksAnimatedScale& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

void CContainerTracksAnimatedScale::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    int eventCount = stream->ReadInt();
    m_unk_4.clear();

    for (int i = 0; i < eventCount; ++i)
    {
        m_unk_4.push_back(CContainerTrackAnimatedScaleEvent());
        m_unk_4.back().Load(stream);
    }
}
