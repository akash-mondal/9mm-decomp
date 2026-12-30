#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTrackPosEvent.h"
#include "game/CMemoryStream.h"

CContainerTracksAnimatedPos::CContainerTracksAnimatedPos()
{
}

CContainerTracksAnimatedPos::CContainerTracksAnimatedPos(
    const CContainerTracksAnimatedPos& other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

DEFINED_IN_HEADER(CContainerTracksAnimatedPos::~CContainerTracksAnimatedPos() throw()
{
})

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
