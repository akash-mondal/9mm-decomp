#include "game/CComponentMotion.h"
#include "game/CMemoryStream.h"

CComponentMotion::CComponentMotion() throw()
{
}

void CComponentMotion::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    stream->ReadString(m_unk_8);
    m_unk_C = stream->ReadFloat();
    stream->ReadString(m_unk_10);
    m_unk_14 = stream->ReadFloat();
    stream->ReadString(m_unk_18);
    m_unk_1C = stream->ReadFloat();
    stream->ReadString(m_unk_20);
    m_unk_24 = stream->ReadFloat();
    stream->ReadString(m_unk_28);
    m_unk_2C = stream->ReadFloat();
    stream->ReadString(m_unk_30);
    m_unk_34 = stream->ReadFloat();
    stream->ReadString(m_unk_38);
    m_unk_3C = stream->ReadFloat();
}

inline __attribute__((used)) CComponentMotion::~CComponentMotion()
{
}
