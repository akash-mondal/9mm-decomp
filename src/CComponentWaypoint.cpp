#include "game/CComponentWaypoint.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

CComponentWaypoint::~CComponentWaypoint()
{
}

void CComponentWaypoint::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8 = memoryStream->ReadChar() != '\0';
    m_unk_C = memoryStream->ReadFloat();
    m_unk_10 = memoryStream->ReadFloat();
    m_unk_14 = memoryStream->ReadFloat();
    m_unk_18 = memoryStream->ReadInt();
    m_unk_1C = memoryStream->ReadChar() != '\0';
    m_unk_1D = memoryStream->ReadChar() != '\0';
    m_unk_1E = memoryStream->ReadChar() != '\0';
    m_unk_1F = memoryStream->ReadChar() != '\0';
    m_unk_20 = memoryStream->ReadChar() != '\0';
    m_unk_24 = memoryStream->ReadFloat();
    m_unk_28 = memoryStream->ReadChar() != '\0';
}
