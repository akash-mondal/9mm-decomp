#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"

#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTrackPosEvent.h"
#include "game/CMemoryStream.h"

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
std::vector<CContainerTrackPosEvent>::vector(
    const std::vector<CContainerTrackPosEvent>&)
    __attribute__((noinline));

CContainerTracksAnimatedPos::CContainerTracksAnimatedPos()
{
}

__attribute__((noinline, optnone))
CContainerTracksAnimatedPos::CContainerTracksAnimatedPos(
    const CContainerTracksAnimatedPos& other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

__attribute__((noinline, optnone))
CContainerTracksAnimatedPos::~CContainerTracksAnimatedPos()
{
}

CContainerTracksAnimatedPos& CContainerTracksAnimatedPos::operator=(
    const CContainerTracksAnimatedPos& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

void CContainerTracksAnimatedPos::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    int eventCount = stream->ReadInt();
    m_unk_4.clear();

    for (int i = 0; i < eventCount; ++i)
    {
        m_unk_4.push_back(CContainerTrackPosEvent());
        m_unk_4.back().Load(stream);
    }
}
