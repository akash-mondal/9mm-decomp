#include "game/CComponentBuiltinCollisionBox.h"
#include "game/CMemoryStream.h"

void CComponentBuiltinCollisionBox::Load(CMemoryStream* stream)
{
    m_unk_4.X = stream->ReadFloat();
    m_unk_4.Y = stream->ReadFloat();
    m_unk_4.Z = stream->ReadFloat();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadInt();
    m_unk_1C = stream->ReadInt();
    m_unk_20 = stream->ReadInt();
    m_unk_24 = stream->ReadInt();
    m_unk_28 = stream->ReadInt();
}

DEFINED_IN_HEADER(CComponentBuiltinCollisionBox::~CComponentBuiltinCollisionBox() {})

