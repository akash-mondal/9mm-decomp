#include "game/CComponentRemotePlayerComponent.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CComponentRemotePlayerComponent::~CComponentRemotePlayerComponent() {})

void CComponentRemotePlayerComponent::Load(CMemoryStream* stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadFloat();
    m_unk_1C = stream->ReadFloat();
    m_unk_20 = stream->ReadFloat();
    m_unk_24 = stream->ReadFloat();
    m_unk_28 = stream->ReadFloat();
    m_unk_2C = stream->ReadFloat();
    m_unk_30 = stream->ReadFloat();
    m_unk_34 = stream->ReadFloat();
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadFloat();
    m_unk_40 = stream->ReadFloat();
    m_unk_44 = stream->ReadFloat();
    m_unk_48 = stream->ReadFloat();
    m_unk_4C = stream->ReadFloat();
    m_unk_50 = stream->ReadInt();
    m_unk_54 = stream->ReadInt();
    m_unk_58 = stream->ReadInt();
}
