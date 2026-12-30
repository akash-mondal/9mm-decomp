#include "game/CContainerFilter.h"
#include "game/CContainerFilterNode.h"
#include "game/CMemoryStream.h"

template <>
void std::vector<CContainerFilterNode>::push_back(const CContainerFilterNode &) __attribute__((noinline));

void CContainerFilter::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    m_unk_0.clear();
    for (int i = 0; i < count; ++i) {
        CContainerFilterNode node;
        m_unk_0.push_back(node);
        m_unk_0.back().Load(stream);
    }
}
