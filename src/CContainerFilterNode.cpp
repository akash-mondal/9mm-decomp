#include "game/CContainerFilterNode.h"
#include "game/CMemoryStream.h"

void CContainerFilterNode::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadFloat();
}
