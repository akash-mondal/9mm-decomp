#include "game/CContainerTracksAnimatedObject.h"
#include "game/CMemoryStream.h"
#include "game/CContainerTrackAnimatedEvent.h"
#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTracksAnimatedRot.h"
#include "game/CContainerTracksAnimatedScale.h"
#include "game/CContainerTrackAnimatedScript.h"
#include "game/CContainerTrackAnimatedScriptEvent.h"
#include "game/CContainerTrackAnimatedSound.h"
#include "game/CContainerTrackAnimatedSoundEvent.h"

void CContainerTracksAnimatedObject::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();

    int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_4.push_back(CContainerTrackAnimatedEvent());
        m_unk_4.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_10.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_10.push_back(CContainerTracksAnimatedPos());
        m_unk_10.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_1C.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_1C.push_back(CContainerTracksAnimatedRot());
        m_unk_1C.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_28.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_28.push_back(CContainerTracksAnimatedScale());
        m_unk_28.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_34.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_34.push_back(CContainerTrackAnimatedScript());
        m_unk_34.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_40.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_40.push_back(CContainerTrackAnimatedSound());
        m_unk_40.back().Load(stream);
    }
}
