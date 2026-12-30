#include "game/CComponentBuiltinCylinder.h"
#include "game/CMemoryStream.h"

void CComponentBuiltinCylinder::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadChar() != '\0';
    m_unk_10 = stream->ReadInt();
    m_unk_14.c[0] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_14.c[1] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_14.c[2] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_14.c[3] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_18 = stream->ReadInt();
    m_unk_1C.c[0] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_1C.c[1] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_1C.c[2] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_1C.c[3] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_20 = stream->ReadInt();
    m_unk_24 = stream->ReadInt();
    m_unk_28 = stream->ReadInt();
    m_unk_2C.c[0] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_2C.c[1] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_2C.c[2] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_2C.c[3] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_30.c[0] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_30.c[1] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_30.c[2] = static_cast<unsigned char>(stream->ReadChar());
    m_unk_30.c[3] = static_cast<unsigned char>(stream->ReadChar());
}

CComponentBuiltinCylinder::~CComponentBuiltinCylinder()
{
}
