#include "game/CComponentSoldierAI.h"
#include "game/CContainerRelations.h"
#include "game/CMemoryStream.h"

void CComponentSoldierAI::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
    m_unk_9 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadInt();
    stream->ReadString(m_unk_18);
    m_unk_1C = stream->ReadInt();
    m_unk_20 = stream->ReadInt();
    stream->ReadString(m_unk_24);
    m_unk_28 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
    m_unk_2C = stream->ReadFloat();
    m_unk_30 = stream->ReadFloat();
    m_unk_34 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
    m_unk_38 = stream->ReadInt();
    m_unk_3C = stream->ReadInt();

    int count = stream->ReadInt();
    m_unk_40.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_40.push_back(CContainerRelations());
        m_unk_40.back().Load(stream);
    }

    stream->ReadString(m_unk_4C);
    stream->ReadString(m_unk_50);
    m_unk_54 = stream->ReadInt();
    m_unk_58 = stream->ReadInt();
    m_unk_5C = stream->ReadInt();
    m_unk_60 = stream->ReadInt();
    m_unk_64 = stream->ReadInt();
    m_unk_68 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
}
