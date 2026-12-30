#include "game/CComponentBase.h"
#include "game/CMemoryStream.h"

void CComponentBase::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8.X = stream->ReadFloat();
    m_unk_8.Y = stream->ReadFloat();
    m_unk_8.Z = stream->ReadFloat();
    m_unk_14.X = stream->ReadFloat();
    m_unk_14.Y = stream->ReadFloat();
    m_unk_14.Z = stream->ReadFloat();
    m_unk_20.X = stream->ReadFloat();
    m_unk_20.Y = stream->ReadFloat();
    m_unk_20.Z = stream->ReadFloat();
    m_unk_2C = stream->ReadChar() != '\0';
}

DEFINED_IN_HEADER(CComponentBase::~CComponentBase() {})
