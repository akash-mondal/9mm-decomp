#include "game/CComponentPlayerBaseComponent.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CComponentPlayerBaseComponent::~CComponentPlayerBaseComponent() {})

void CComponentPlayerBaseComponent::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
}
