#include "game/CContainerCapsule.h"
#include "game/CMemoryStream.h"

void CContainerCapsule::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadFloat();
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadFloat();
    m_unk_1C = stream->ReadFloat();
    m_unk_20 = stream->ReadFloat();
    m_unk_24 = stream->ReadFloat();
    stream->ReadString(m_unk_28);
    m_unk_2C = stream->ReadInt();
}
