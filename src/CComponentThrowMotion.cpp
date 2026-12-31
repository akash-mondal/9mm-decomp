#include "game/CComponentThrowMotion.h"
#include "game/CMemoryStream.h"

void CComponentThrowMotion::Load(CMemoryStream* stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadInt();
    m_unk_C.X = stream->ReadFloat();
    m_unk_C.Y = stream->ReadFloat();
    m_unk_C.Z = stream->ReadFloat();
    m_unk_18 = stream->ReadInt();
    m_unk_1C = stream->ReadInt();
}

DEFINED_IN_HEADER(CComponentThrowMotion::~CComponentThrowMotion() {})
