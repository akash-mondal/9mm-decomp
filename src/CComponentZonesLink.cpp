#include "game/CComponentZonesLink.h"
#include "game/CMemoryStream.h"

void CComponentZonesLink::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadChar() != '\0';
    m_unk_10 = stream->ReadInt();
}

inline __attribute__((used)) CComponentZonesLink::~CComponentZonesLink()
{
}
