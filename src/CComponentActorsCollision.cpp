#include "game/CComponentActorsCollision.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

CComponentActorsCollision::~CComponentActorsCollision()
{
}

void CComponentActorsCollision::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadFloat();
    m_unk_8 = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadFloat();
}
