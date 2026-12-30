#include "game/CTemplateLevelPool.h"
#include "game/CMemoryStream.h"

CTemplateLevelPool::~CTemplateLevelPool()
{
}

void CTemplateLevelPool::Load(CMemoryStream *stream)
{
    CComponentLevelPool::Load(stream);
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadChar() != 0;
}
