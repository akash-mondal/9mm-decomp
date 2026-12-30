#include "game/CContainerCoverPoint.h"
#include "game/CMemoryStream.h"

void CContainerCoverPoint::Load(CMemoryStream* stream)
{
    m_unk_0.X = stream->ReadFloat();
    m_unk_0.Y = stream->ReadFloat();
    m_unk_0.Z = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadChar() != '\0';
    m_unk_19 = stream->ReadChar() != '\0';
    m_unk_1A = stream->ReadChar() != '\0';
    m_unk_1C = stream->ReadFloat();
}
