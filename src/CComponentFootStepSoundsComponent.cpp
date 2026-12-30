#include "game/CComponentFootStepSoundsComponent.h"
#include "game/CMemoryStream.h"
#include "game/CContainerSurfaceSoundList.h"
#include "game/CContainerSoundsForSurfaces.h"

void CComponentFootStepSoundsComponent::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    int count = stream->ReadInt();

    m_unk_8.clear();

    for (int i = 0; i < count; ++i)
    {
        m_unk_8.push_back(CContainerSoundsForSurfaces());
        m_unk_8.back().Load(stream);
    }
}

DEFINED_IN_HEADER(CComponentFootStepSoundsComponent::~CComponentFootStepSoundsComponent() {})
