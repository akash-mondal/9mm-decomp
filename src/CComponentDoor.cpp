#include "game/CComponentDoor.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

CComponentDoor::~CComponentDoor()
{
}

void CComponentDoor::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_8);
    memoryStream->ReadString(m_unk_C);
    memoryStream->ReadString(m_unk_10);
    memoryStream->ReadString(m_unk_14);
    m_unk_18 = memoryStream->ReadChar() != '\0';
    m_unk_19 = memoryStream->ReadChar() != '\0';
    m_unk_1A = memoryStream->ReadChar() != '\0';
    m_unk_1B = memoryStream->ReadChar() != '\0';
    memoryStream->ReadString(m_unk_1C);
    memoryStream->ReadString(m_unk_20);
    m_unk_24 = memoryStream->ReadInt();
    m_unk_28 = memoryStream->ReadInt();
}
