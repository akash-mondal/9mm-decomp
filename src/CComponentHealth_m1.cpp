#include "game/CComponentHealth.h"
#include "game/CMemoryStream.h"
#include "game/CContainerAnimation.h"
#include "game/CContainerAnimation_.h"
#include "game/CContainerAnimation__.h"

void CComponentHealth::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadChar() != 0;
    m_unk_C = stream->ReadInt();

    int count = stream->ReadInt();
    m_unk_10.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_10.push_back(CContainerAnimation());
        m_unk_10.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_1C.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_1C.push_back(CContainerAnimation_());
        m_unk_1C.back().Load(stream);
    }

    count = stream->ReadInt();
    m_unk_28.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_28.push_back(CContainerAnimation__());
        m_unk_28.back().Load(stream);
    }

    stream->ReadString(m_unk_34);
    stream->ReadString(m_unk_38);
    stream->ReadString(m_unk_3C);
    stream->ReadString(m_unk_40);
}
