#include "game/CComponentWeapon.h"
#include "game/CContainerSounds_.h"
#include "game/CMemoryStream.h"

void CComponentWeapon::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    m_unk_C = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != '\0';
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadInt();
    m_unk_1C = stream->ReadInt();
    m_unk_20 = stream->ReadInt();
    m_unk_24 = stream->ReadInt();
    m_unk_28 = stream->ReadFloat();
    m_unk_2C = stream->ReadFloat();
    m_unk_30 = stream->ReadFloat();
    m_unk_34 = stream->ReadFloat();
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadFloat();
    m_unk_40 = stream->ReadFloat();
    m_unk_44 = stream->ReadInt();
    m_unk_48 = stream->ReadInt();
    m_unk_4C = stream->ReadInt();
    m_unk_50 = stream->ReadInt();
    m_unk_54 = stream->ReadFloat();
    m_unk_58 = stream->ReadInt();
    m_unk_5C = stream->ReadInt();
    m_unk_60 = stream->ReadInt();
    m_unk_64 = stream->ReadInt();
    stream->ReadString(m_unk_68);
    m_unk_6C = stream->ReadInt();
    m_unk_70 = stream->ReadInt();
    m_unk_74 = stream->ReadInt();
    stream->ReadString(m_unk_78);
    stream->ReadString(m_unk_7C);

    int count = stream->ReadInt();
    m_unk_80.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_80.push_back(CContainerSounds_());
        m_unk_80.back().Load(stream);
    }

    stream->ReadString(m_unk_8C);
    stream->ReadString(m_unk_90);
    stream->ReadString(m_unk_94);
}
