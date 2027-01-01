#include "game/CComponentLensFlare.h"
#include "game/CContainerFlare.h"
#include "game/CMemoryStream.h"

#pragma clang optimize off

DEFINED_IN_HEADER(CComponentLensFlare::~CComponentLensFlare() {})

DEFINED_IN_HEADER(void CComponentLensFlare::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadFloat();

    const int flareCount = stream->ReadInt();
    m_unk_14.clear();
    for (int i = 0; i < flareCount; ++i)
    {
        {
            CContainerFlare flare;
            m_unk_14.push_back(flare);
        }
        m_unk_14.back().Load(stream);
    }
})

#pragma clang optimize on
