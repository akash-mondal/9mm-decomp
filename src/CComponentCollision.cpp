#include "game/CComponentCollision.h"
#include "game/CMemoryStream.h"
#include "game/CContainerCollisionLink.h"

void CComponentCollision::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != 0;
    m_unk_5 = stream->ReadChar() != 0;
    m_unk_6 = stream->ReadChar() != 0;
    stream->ReadString(m_unk_8);

    int count = stream->ReadInt();
    m_unk_C.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_C.push_back(CContainerCollisionLink());
        m_unk_C.back().Load(stream);
    }
    m_unk_18 = stream->ReadInt();
}

CComponentCollision::CComponentCollision()
{
}

void CContainerCollisionLink::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadInt();
}
