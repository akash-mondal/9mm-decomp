#include "game/CComponentCinematic.h"
#include "game/CContainerTracksGame.h"
#include "game/CContainerTrackCinematicGameEvent.h"
#include "game/CContainerTrackCinematicSound.h"
#include "game/CContainerTrackCinematicScript.h"
#include "game/CContainerTrackCinematicCamera.h"
#include "game/CContainerTrackCinematicCameraEvent.h"
#include "game/CContainerTracksAnimatedObject.h"
#include "game/CContainerTrackAnimatedEvent.h"
#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTracksAnimatedRot.h"
#include "game/CContainerTracksAnimatedScale.h"
#include "game/CContainerTrackAnimatedScript.h"
#include "game/CContainerTrackAnimatedSound.h"
#include "game/CMemoryStream.h"

void CComponentCinematic::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = static_cast<char>(stream->ReadChar()) != '\0';
    m_unk_C = stream->ReadFloat();
    m_unk_10 = static_cast<char>(stream->ReadChar()) != '\0';
    m_unk_11 = static_cast<char>(stream->ReadChar()) != '\0';
    m_unk_12 = static_cast<char>(stream->ReadChar()) != '\0';

    int count = stream->ReadInt();
    m_unk_14.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_14.push_back(CContainerTracksGame());
        m_unk_14.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_20.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_20.push_back(CContainerTrackCinematicSound());
        m_unk_20.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_2C.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_2C.push_back(CContainerTrackCinematicScript());
        m_unk_2C.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_38.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_38.push_back(CContainerTrackCinematicCamera());
        m_unk_38.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_44.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_44.push_back(CContainerTracksAnimatedObject());
        m_unk_44.back().Load(stream);
    }
}
