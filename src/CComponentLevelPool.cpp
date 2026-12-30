#include "game/CComponentLevelPool.h"
#include "game/CContainerPool.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CComponentLevelPool::~CComponentLevelPool() {})

void EmitComponentLevelPoolDestructor(CComponentLevelPool *pool)
{
    pool->~CComponentLevelPool();
}

void CComponentLevelPool::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();

    m_unk_4.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_4.push_back(CContainerPool());
        m_unk_4.back().Load(stream);
    }
}
