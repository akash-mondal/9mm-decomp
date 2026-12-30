#include "game/CComponentBullet.h"
#include "game/CContainerSurface.h"
#include "game/CMemoryStream.h"

CComponentBullet::CComponentBullet()
{
}

void CComponentBullet::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadInt();

    int count = stream->ReadInt();
    m_unk_1C.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_1C.push_back(CContainerSurface());
        m_unk_1C.back().m_unk_0 = stream->ReadInt();
    }

    m_unk_28 = stream->ReadInt();
    m_unk_2C = stream->ReadInt();
    m_unk_30 = stream->ReadInt();
    m_unk_34 = stream->ReadFloat();
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadChar() != '\0';
}

__attribute__((noinline)) inline CComponentBullet::~CComponentBullet()
{
}

