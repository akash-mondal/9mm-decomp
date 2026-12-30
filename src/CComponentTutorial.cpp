#include "game/CComponentTutorial.h"
#include "game/CMemoryStream.h"

void CComponentTutorial::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadInt();
    m_unk_1C = stream->ReadInt();
    m_unk_20 = stream->ReadInt();
}

DEFINED_IN_HEADER(CComponentTutorial::~CComponentTutorial() {})
