#include "game/CComponentBuiltinPlane.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CComponentBuiltinPlane::Load(CMemoryStream *memoryStream)
{
    m_unk_4.X = memoryStream->ReadFloat();
    m_unk_4.Y = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadInt();
    m_color.c[0] = memoryStream->ReadChar();
    m_color.c[1] = memoryStream->ReadChar();
    m_color.c[2] = memoryStream->ReadChar();
    m_color.c[3] = memoryStream->ReadChar();
}
