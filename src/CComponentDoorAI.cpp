#include "game/CComponentDoorAI.h"
#include "game/CMemoryStream.h"

CComponentDoorAI::CComponentDoorAI()
{
}

void CComponentDoorAI::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    stream->ReadString(m_unk_8);
    stream->ReadString(m_unk_C);
}

inline __attribute__((used)) CComponentDoorAI::~CComponentDoorAI()
{
}

