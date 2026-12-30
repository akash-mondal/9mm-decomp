#include "Structs/SA_State.h"
#include "game/CMemoryStream.h"

namespace Structs {

SA_State::SA_State()
{
}

SA_State::~SA_State()
{
}

void SA_State::Read(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadInt();
    stream->ReadString(m_unk_C);
    m_unk_10 = stream->ReadInt();

    m_unk_18 = new int *[m_unk_10];
    m_unk_14 = new int[m_unk_10];

    for (int i = 0; i < m_unk_10; ++i)
    {
        m_unk_14[i] = stream->ReadInt();
        m_unk_18[i] = new int[m_unk_14[i]];

        for (int j = 0; j < m_unk_14[i]; ++j)
            m_unk_18[i][j] = stream->ReadInt();
    }
}

}
