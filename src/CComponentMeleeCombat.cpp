#include "game/CComponentMeleeCombat.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CComponentMeleeCombat::~CComponentMeleeCombat() {})

void CComponentMeleeCombat::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != '\0';
    m_unk_5 = stream->ReadChar() != '\0';
}
