#include "game/CContainerTrackAnimatedSound.h"
#include "game/CContainerTrackAnimatedSoundEvent.h"
#include "game/CMemoryStream.h"

void CContainerTrackAnimatedSound::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    m_unk_0.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_0.push_back(CContainerTrackAnimatedSoundEvent());
        m_unk_0.back().Load(stream);
    }
}
