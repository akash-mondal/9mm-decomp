#include "game/CContainerWave.h"
#include "game/CContainerEnemy.h"
#include "game/CMemoryStream.h"

void CContainerWave::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    m_unk_0.clear();

    for (int i = 0; i < count; ++i) {
        CContainerEnemy enemy = CContainerEnemy();
        m_unk_0.push_back(enemy);
        m_unk_0.back().Load(stream);
    }

    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
}
