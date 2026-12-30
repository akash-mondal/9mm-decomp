#include "game/CComponentPlayerComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CComponentPlayerComponent::~CComponentPlayerComponent() {})

void CComponentPlayerComponent::Load(CMemoryStream *memoryStream)
{
    memoryStream->ReadString(m_unk_4);
    m_unk_8 = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadFloat();
    m_unk_10 = memoryStream->ReadFloat();
    m_unk_14 = memoryStream->ReadFloat();
    m_unk_18 = memoryStream->ReadFloat();
    m_unk_1C = memoryStream->ReadFloat();
    m_unk_20 = memoryStream->ReadFloat();
    m_unk_24 = memoryStream->ReadFloat();
    m_unk_28 = memoryStream->ReadFloat();
    m_unk_2C = memoryStream->ReadFloat();
    m_unk_30 = memoryStream->ReadFloat();
    m_unk_34 = memoryStream->ReadFloat();
    m_unk_38 = memoryStream->ReadFloat();
    m_unk_3C = memoryStream->ReadFloat();
    m_unk_40 = memoryStream->ReadFloat();
    m_unk_44 = memoryStream->ReadFloat();
    m_unk_48 = memoryStream->ReadFloat();
    m_unk_4C = memoryStream->ReadInt();
    m_unk_50 = memoryStream->ReadInt();
    m_unk_54 = memoryStream->ReadInt();
}
