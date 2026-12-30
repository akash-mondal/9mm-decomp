#include "game/CComponentProjectile.h"
#include "game/CContainerSounds.h"
#include "game/CMemoryStream.h"

template <>
void std::vector<CContainerSounds>::push_back(const CContainerSounds &) __attribute__((noinline));

void CComponentProjectile::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != '\0';
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadInt();
    stream->ReadString(m_unk_1C);
    stream->ReadString(m_unk_20);
    m_unk_24 = stream->ReadFloat();
    m_unk_28 = stream->ReadFloat();
    stream->ReadString(m_unk_2C);

    int soundCount = stream->ReadInt();
    m_unk_30.clear();
    for (int i = 0; i < soundCount; ++i)
    {
        m_unk_30.push_back(CContainerSounds());
        stream->ReadString(m_unk_30.back().m_unk_0);
    }

    m_unk_3C = stream->ReadChar() != '\0';
    stream->ReadString(m_unk_40);
    stream->ReadString(m_unk_44);
    m_unk_48 = stream->ReadFloat();
}
