#include "game/CComponentJumpZone.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CComponentJumpZone::~CComponentJumpZone() {})

void CComponentJumpZone::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != '\0';
    m_unk_8 = stream->ReadInt();
}
