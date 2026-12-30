#if defined(__clang__)
#pragma clang attribute push (__attribute__((optnone)), apply_to = function)
#endif

#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "game/CContainerTrackAnimatedScaleEvent.h"
#include "game/CContainerTracksAnimatedScale.h"
#include "game/CMemoryStream.h"

#if defined(__clang__)
#pragma clang attribute pop
#endif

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
    std::vector<CContainerTrackAnimatedScaleEvent>& events =
        static_cast<std::vector<CContainerTrackAnimatedScaleEvent>&>(*this);
    int eventCount = stream->ReadInt();
    events.clear();

    for (int i = 0; i < eventCount; ++i)
    {
        events.push_back(CContainerTrackAnimatedScaleEvent());
        events.back().Load(stream);
    }
}
