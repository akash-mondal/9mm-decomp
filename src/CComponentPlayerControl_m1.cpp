#include "game/CComponentPlayerControl.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CComponentPlayerControl::Load(CMemoryStream* stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadInt();
    m_unk_1C = stream->ReadInt();
    m_unk_20 = stream->ReadInt();
    m_unk_24 = stream->ReadInt();
    m_unk_28 = stream->ReadInt();
    m_unk_2C = stream->ReadInt();
    m_unk_30 = stream->ReadChar() != '\0';
    m_unk_34 = stream->ReadFloat();
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadFloat();
    m_unk_40 = stream->ReadFloat();
    m_unk_44 = stream->ReadFloat();
    m_unk_48 = stream->ReadFloat();
    m_unk_4C = stream->ReadFloat();
    m_unk_50 = stream->ReadFloat();
    m_unk_54 = stream->ReadFloat();
    m_unk_58 = stream->ReadFloat();
    m_unk_5C = stream->ReadChar() != '\0';
    m_unk_5D = stream->ReadChar() != '\0';
    m_unk_60 = stream->ReadFloat();
    m_unk_64 = stream->ReadFloat();
    m_unk_68 = stream->ReadFloat();
    m_unk_6C = stream->ReadFloat();
    m_unk_70 = stream->ReadFloat();
    m_unk_74 = stream->ReadChar() != '\0';
    m_unk_78 = stream->ReadFloat();
    m_unk_7C = stream->ReadFloat();
    m_unk_80 = stream->ReadFloat();
    m_unk_84 = stream->ReadFloat();
    m_unk_88 = stream->ReadFloat();
    m_unk_8C = stream->ReadFloat();
    m_unk_90 = stream->ReadFloat();
    m_unk_94 = stream->ReadFloat();
    m_unk_98 = stream->ReadChar() != '\0';
    m_unk_9C = stream->ReadFloat();
    m_unk_A0 = stream->ReadFloat();
    m_unk_A4 = stream->ReadFloat();
    m_unk_A8 = stream->ReadFloat();
    m_unk_AC = stream->ReadFloat();
    m_unk_B0 = stream->ReadFloat();
    m_unk_B4 = stream->ReadFloat();
    m_unk_B8 = stream->ReadFloat();
}

DEFINED_IN_HEADER(CComponentPlayerControl::~CComponentPlayerControl() {})
