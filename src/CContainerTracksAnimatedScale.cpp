#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "game/CContainerTrackAnimatedScaleEvent.h"


#include "game/CContainerTracksAnimatedScale.h"
#include "game/CMemoryStream.h"

CContainerTracksAnimatedScale::CContainerTracksAnimatedScale()
{
}

CContainerTracksAnimatedScale::CContainerTracksAnimatedScale(
    const CContainerTracksAnimatedScale& other)
    : glitch::core::stringc(other),
      std::vector<CContainerTrackAnimatedScaleEvent>(other)
{
}

DEFINED_IN_HEADER(CContainerTracksAnimatedScale::~CContainerTracksAnimatedScale() throw()
{
})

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
        event.m_unk_0.X = 0.0f;
        event.m_unk_0.Y = 0.0f;
        event.m_unk_0.Z = 0.0f;
        static_cast<std::vector<CContainerTrackAnimatedScaleEvent>&>(*this).push_back(event);
        static_cast<std::vector<CContainerTrackAnimatedScaleEvent>&>(*this).back().Load(stream);
    }
}
