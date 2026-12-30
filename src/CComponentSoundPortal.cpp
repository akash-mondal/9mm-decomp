#include "game/CComponentSoundPortal.h"
#include "game/CContainerSoundsFront.h"
#include "game/CContainerSoundsBack.h"
#include "game/CMemoryStream.h"

void CComponentSoundPortal::Load(CMemoryStream *stream)
{
    int frontCount = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < frontCount; ++i) {
        m_unk_4.push_back(CContainerSoundsFront());
        m_unk_4.back().Load(stream);
    }

    int backCount = stream->ReadInt();
    m_unk_10.clear();
    for (int i = 0; i < backCount; ++i) {
        m_unk_10.push_back(CContainerSoundsBack());
        m_unk_10.back().Load(stream);
    }
}

DEFINED_IN_HEADER(CComponentSoundPortal::~CComponentSoundPortal() {})

CComponentSoundPortal::CComponentSoundPortal()
{
}
