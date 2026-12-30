#include "game/CComponentBuiltinEffect.h"
#include "game/CMemoryStream.h"

CComponentBuiltinEffect::CComponentBuiltinEffect()
{
}

void CComponentBuiltinEffect::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadInt();
    stream->ReadString(m_unk_C);
    m_unk_10 = stream->ReadChar() != '\0';
}

inline __attribute__((used)) CComponentBuiltinEffect::~CComponentBuiltinEffect()
{
}
