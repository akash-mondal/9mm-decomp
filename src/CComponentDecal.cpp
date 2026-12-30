#include "game/CComponentDecal.h"
#include "game/CMemoryStream.h"

void CComponentDecal::Load(CMemoryStream* stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
}

CComponentDecal::~CComponentDecal()
{
}
