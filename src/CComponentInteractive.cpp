#include "game/CComponentInteractive.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

CComponentInteractive::~CComponentInteractive()
{
}

void CComponentInteractive::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadChar() != '\0';
    m_unk_8 = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadFloat();
    m_unk_10 = memoryStream->ReadFloat();
    m_unk_14 = memoryStream->ReadFloat();
    memoryStream->ReadString(m_unk_18);
    m_unk_1C = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_20);
}
