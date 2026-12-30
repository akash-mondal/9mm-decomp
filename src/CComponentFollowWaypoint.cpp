#include "game/CComponentFollowWaypoint.h"
#include "game/CMemoryStream.h"

void CComponentFollowWaypoint::Load(CMemoryStream* stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
}

CComponentFollowWaypoint::~CComponentFollowWaypoint()
{
}
