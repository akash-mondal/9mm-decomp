#include "game/CContainerFilter.h"
#include "game/CContainerFilterNode.h"
#include "game/CMemoryStream.h"

template <>
void std::vector<CContainerFilterNode>::push_back(const CContainerFilterNode &) ;

void CContainerFilter::Load(CMemoryStream *stream)
{
    const int count = stream->ReadInt();
    m_unk_0.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_0.push_back(CContainerFilterNode());
        m_unk_0.back().Load(stream);
    }
}
