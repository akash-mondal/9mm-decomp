#pragma clang optimize off
#include "include/game/CComponentRollingBarrel.h"
#include "include/game/CMemoryStream.h"

CComponentRollingBarrel::CComponentRollingBarrel()
{
}

void CComponentRollingBarrel::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    stream->ReadString(m_unk_8);
    stream->ReadString(m_unk_C);
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadFloat();
    m_unk_1C = stream->ReadFloat();
}

CComponentRollingBarrel::~CComponentRollingBarrel()
{
}
