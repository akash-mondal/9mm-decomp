#include "game/CComponentPlayerBaseComponent.h"
#include "game/CMemoryStream.h"

inline __attribute__((used)) CComponentPlayerBaseComponent::~CComponentPlayerBaseComponent()
{
}

void CComponentPlayerBaseComponent::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
}
