// CTemplateSpawnpoint.cpp
#include "game/CTemplateSpawnpoint.h"
#include "game/CMemoryStream.h"

CTemplateSpawnpoint::CTemplateSpawnpoint()
{
}

void CTemplateSpawnpoint::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    m_unk_2D = stream->ReadChar() != 0;
    m_unk_2E = stream->ReadChar() != 0;
    m_unk_2F = stream->ReadChar() != 0;
    stream->ReadString(m_unk_30);
}
