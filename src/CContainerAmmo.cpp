#include "game/CContainerAmmo.h"
#include "game/CMemoryStream.h"

void CContainerAmmo::Load(CMemoryStream* stream)
{
    int count = stream->ReadInt();
    m_unk_0.clear();

    for (int i = 0; i < count; ++i)
    {
        m_unk_0.push_back(CContainerBulletCategory());
        m_unk_0.back().Load(stream);
    }
}
