#include "game/CComponentEnemySpawnPoint.h"
#include "game/CContainerNPC.h"
#include "game/CContainerWaypoint.h"
#include "game/CMemoryStream.h"

CComponentEnemySpawnPoint::CComponentEnemySpawnPoint()
    : m_unk_14()
    , m_unk_24()
{
}

inline __attribute__((used)) CComponentEnemySpawnPoint::~CComponentEnemySpawnPoint()
{
}

void CComponentEnemySpawnPoint::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != 0;
    m_unk_5 = stream->ReadChar() != 0;
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();

    int npcCount = stream->ReadInt();
    m_unk_14.clear();
    for (int i = 0; i < npcCount; ++i) {
        m_unk_14.push_back(CContainerNPC());
        m_unk_14.back().m_unk_0 = stream->ReadInt();
    }

    m_unk_20 = stream->ReadInt();

    int waypointCount = stream->ReadInt();
    m_unk_24.clear();
    for (int i = 0; i < waypointCount; ++i) {
        m_unk_24.push_back(CContainerWaypoint());
        m_unk_24.back().m_unk_0 = stream->ReadInt();
    }
}
