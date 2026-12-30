#include "game/CComponentAnimated.h"
#include "game/CContainerFilter.h"
#include "game/CMemoryStream.h"

void CComponentAnimated::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    stream->ReadString(m_unk_8);
    m_unk_C = stream->ReadFloat();
    m_unk_10 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
    m_unk_11 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
    m_unk_12 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;

    int count = stream->ReadInt();
    m_unk_14.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_14.push_back(CContainerFilter());
        m_unk_14.back().Load(stream);
    }

    m_unk_20 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
    m_unk_21 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
    m_unk_22 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
}
