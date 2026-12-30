#include "game/CComponentPlayerAnimation.h"
#include "game/CContainerAnimFile_.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

CComponentPlayerAnimation::CComponentPlayerAnimation() throw()
{
}

DEFINED_IN_HEADER(CComponentPlayerAnimation::~CComponentPlayerAnimation() {})

void CComponentPlayerAnimation::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    int count = stream->ReadInt();
    m_unk_8.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_8.push_back(CContainerAnimFile_());
        stream->ReadString(m_unk_8.back().m_unk_0);
    }
}

CComponentPlayerAnimation::~CComponentPlayerAnimation()
{
}
