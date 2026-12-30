#if defined(__clang__)
#pragma clang attribute push (__attribute__((optnone)), apply_to = function)
#endif

#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "game/CContainerTrackCinematicCameraEvent.h"
#include "game/CContainerTrackCinematicCamera.h"
#include "game/CMemoryStream.h"

#if defined(__clang__)
#pragma clang attribute pop
#endif

CContainerTrackCinematicCamera::CContainerTrackCinematicCamera()
{
}

CContainerTrackCinematicCamera::CContainerTrackCinematicCamera(
    const CContainerTrackCinematicCamera& other)
    : glitch::core::stringc(
          static_cast<const glitch::core::stringc&>(other)),
      std::vector<CContainerTrackCinematicCameraEvent>()
{
}

CContainerTrackCinematicCamera& CContainerTrackCinematicCamera::operator=(
    const CContainerTrackCinematicCamera& other)
{
    glitch::core::stringc::operator=(other);
    std::vector<CContainerTrackCinematicCameraEvent>::operator=(other);
    return *this;
}

void CContainerTrackCinematicCamera::Load(CMemoryStream* stream)
{
    stream->ReadString(static_cast<glitch::core::stringc&>(*this));
    std::vector<CContainerTrackCinematicCameraEvent>& events = *this;
    int eventCount = stream->ReadInt();
    events.clear();

    for (int i = 0; i < eventCount; ++i)
    {
        events.push_back(CContainerTrackCinematicCameraEvent());
        events.back().Load(stream);
    }
}
