#include "game/CComponentPlayerAnimation.h"
#include "game/CContainerAnimFile_.h"
#include "game/CMemoryStream.h"

__attribute__((optnone)) CComponentPlayerAnimation::CComponentPlayerAnimation()
{
}

CComponentPlayerAnimation::~CComponentPlayerAnimation()
{
}

void CComponentPlayerAnimation::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    int count = stream->ReadInt();
    m_unk_8.clear();
    void (std::vector<CContainerAnimFile_>::*volatile pushBack)(const CContainerAnimFile_ &) =
        &std::vector<CContainerAnimFile_>::push_back;
    for (int i = 0; i < count; ++i) {
        (m_unk_8.*pushBack)(CContainerAnimFile_());
        stream->ReadString(m_unk_8.back().m_unk_0);
    }
}
