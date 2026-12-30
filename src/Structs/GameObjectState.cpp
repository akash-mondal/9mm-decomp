#include "Structs/GameObjectState.h"
#include "game/CMemoryStream.h"

namespace Structs {

void GameObjectState::Read(CMemoryStream *stream)
{
    SA_State::Read(stream);
    stream->ReadString(m_unk_1C);
    m_unk_20 = stream->ReadInt();
    m_unk_24 = stream->ReadInt();
    m_unk_28 = stream->ReadInt();
    m_unk_2C = stream->ReadInt();
    m_unk_30 = stream->ReadInt();
    stream->ReadString(m_unk_34);
}

GameObjectState::GameObjectState() throw()
    : SA_State(), m_unk_1C(), m_unk_34()
{
}

}
