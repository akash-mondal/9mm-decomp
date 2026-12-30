#include "game/CComponentBuiltinBox.h"
#include "game/CMemoryStream.h"

void CComponentBuiltinBox::Load(CMemoryStream *stream)
{
    m_unk_4.X = stream->ReadFloat();
    m_unk_4.Y = stream->ReadFloat();
    m_unk_4.Z = stream->ReadFloat();

    m_unk_10 = stream->ReadInt();
    m_unk_14.c[0] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_14.c[1] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_14.c[2] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_14.c[3] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_18 = stream->ReadInt();
    m_unk_1C.c[0] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_1C.c[1] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_1C.c[2] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_1C.c[3] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_20 = stream->ReadInt();
    m_unk_24.c[0] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_24.c[1] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_24.c[2] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_24.c[3] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_28 = stream->ReadInt();
    m_unk_2C.c[0] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_2C.c[1] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_2C.c[2] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_2C.c[3] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_30 = stream->ReadInt();
    m_unk_34.c[0] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_34.c[1] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_34.c[2] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_34.c[3] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_38 = stream->ReadInt();
    m_unk_3C.c[0] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_3C.c[1] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_3C.c[2] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
    m_unk_3C.c[3] = static_cast<unsigned char>(reinterpret_cast<unsigned long>(stream->ReadChar()));
}
