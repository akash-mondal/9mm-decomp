#include "game/CComponentGrenade.h"
#include "game/CContainerGrenadeSound.h"
#include "game/CMemoryStream.h"

template <>
void std::vector<CContainerGrenadeSound>::push_back(const CContainerGrenadeSound &)
    __attribute__((noinline));

CComponentGrenade::CComponentGrenade()
{
}

inline __attribute__((used)) CComponentGrenade::~CComponentGrenade()
{
}

void CComponentGrenade::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadChar() != 0;
    m_unk_1C = stream->ReadInt();
    stream->ReadString(m_unk_20);
    stream->ReadString(m_unk_24);

    int count = stream->ReadInt();
    m_unk_28.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_28.push_back(CContainerGrenadeSound());
        stream->ReadString(m_unk_28.back().m_unk_0);
    }
}
