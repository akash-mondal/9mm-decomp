#include "game/CComponentTrigger.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

CComponentTrigger::~CComponentTrigger()
{
}

void CComponentTrigger::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8 = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadFloat();
    m_unk_10 = memoryStream->ReadFloat();
    m_unk_14 = memoryStream->ReadFloat();
    m_unk_18 = memoryStream->ReadFloat();
    m_unk_1C = memoryStream->ReadFloat();
    m_unk_20 = memoryStream->ReadInt();
    m_unk_24 = memoryStream->ReadChar() != '\0';
    memoryStream->ReadString(m_unk_28);
    m_unk_2C = memoryStream->ReadInt();
}
