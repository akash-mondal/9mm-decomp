#include "game/CComponentNPCAnimated.h"
#include "game/CContainerAnimFile.h"
#include "game/CMemoryStream.h"

void CComponentNPCAnimated::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_4.push_back(CContainerAnimFile());
        stream->ReadString(m_unk_4.back().m_unk_0);
    }
}

inline CComponentNPCAnimated::~CComponentNPCAnimated()
{
}
