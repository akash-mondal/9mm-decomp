#include "game/CContainerTracksAnimatedRot.h"
#include "game/CContainerTrackRotEvent.h"
#include "game/CMemoryStream.h"

CContainerTracksAnimatedRot::CContainerTracksAnimatedRot()
{
}

DEFINED_IN_HEADER(CContainerTracksAnimatedRot::~CContainerTracksAnimatedRot() throw()
{
})

void CContainerTracksAnimatedRot::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    const int count = stream->ReadInt();
    m_unk_4.clear();

    for (int i = 0; i < count; ++i)
    {
        {
            CContainerTrackRotEvent event;
            m_unk_4.push_back(event);
        }
        m_unk_4.back().Load(stream);
    }
}

CContainerTracksAnimatedRot::CContainerTracksAnimatedRot(const CContainerTracksAnimatedRot &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerTracksAnimatedRot &CContainerTracksAnimatedRot::operator=(const CContainerTracksAnimatedRot &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}
