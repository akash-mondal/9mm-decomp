#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "game/CContainerTrackAnimatedScaleEvent.h"

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

#include "game/CContainerTracksAnimatedScale.h"
#include "game/CMemoryStream.h"

CContainerTracksAnimatedScale::CContainerTracksAnimatedScale()
{
}

__attribute__((noinline, optnone))
CContainerTracksAnimatedScale::CContainerTracksAnimatedScale(
    const CContainerTracksAnimatedScale& other)
    : glitch::core::stringc(other),
      std::vector<CContainerTrackAnimatedScaleEvent>(other)
{
}

CContainerTracksAnimatedScale::~CContainerTracksAnimatedScale()
{
}

CContainerTracksAnimatedScale& CContainerTracksAnimatedScale::operator=(
    const CContainerTracksAnimatedScale& other)
{
    glitch::core::stringc::operator=(other);
    std::vector<CContainerTrackAnimatedScaleEvent>::operator=(other);
    return *this;
}

void CContainerTracksAnimatedScale::Load(CMemoryStream* stream)
{
    stream->ReadString(static_cast<glitch::core::stringc&>(*this));
    int eventCount = stream->ReadInt();
    static_cast<std::vector<CContainerTrackAnimatedScaleEvent>&>(*this).clear();

    for (int i = 0; i < eventCount; ++i)
    {
        CContainerTrackAnimatedScaleEvent event;
        event.m_unk_0 = 0.0f;
        event.m_unk_4 = 0.0f;
        event.m_unk_8 = 0.0f;
        static_cast<std::vector<CContainerTrackAnimatedScaleEvent>&>(*this).push_back(event);
        static_cast<std::vector<CContainerTrackAnimatedScaleEvent>&>(*this).back().Load(stream);
    }
}
