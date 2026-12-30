#include "game/CComponentPickableItem.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

CComponentPickableItem::~CComponentPickableItem()
{
}

void CComponentPickableItem::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8 = memoryStream->ReadInt();
    m_unk_C = memoryStream->ReadInt();
    m_unk_10 = memoryStream->ReadInt();
    m_unk_14 = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_18);
    memoryStream->ReadString(m_unk_1C);
    m_unk_20 = memoryStream->ReadInt();
    m_unk_24 = memoryStream->ReadInt();
    m_unk_28 = memoryStream->ReadFloat();
    memoryStream->ReadString(m_unk_2C);
    memoryStream->ReadString(m_unk_30);
    memoryStream->ReadString(m_unk_34);
}
