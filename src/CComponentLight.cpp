#include "game/CComponentLight.h"
#include "game/CMemoryStream.h"

CComponentLight::~CComponentLight()
{
}

void CComponentLight::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = static_cast<unsigned char>(stream->ReadChar());
    m_unk_9 = static_cast<unsigned char>(stream->ReadChar());
    m_unk_A = static_cast<unsigned char>(stream->ReadChar());
    m_unk_B = static_cast<unsigned char>(stream->ReadChar());
    m_unk_C = stream->ReadChar() != 0;
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
}
