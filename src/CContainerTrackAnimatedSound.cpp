#include "game/CContainerTrackAnimatedSound.h"
#include "game/CContainerTrackAnimatedSoundEvent.h"
#include "game/CMemoryStream.h"

static inline void ClearAnimatedSounds(
    std::vector<CContainerTrackAnimatedSoundEvent> &sounds)
{
    sounds.clear();
}

void CContainerTrackAnimatedSound::Load(CMemoryStream *stream)
{
    int count = stream->ReadInt();
    int i = 0;
    ClearAnimatedSounds(m_unk_0);

    for (; i < count; ++i)
    {
        m_unk_0.push_back(CContainerTrackAnimatedSoundEvent());
        m_unk_0.back().Load(stream);
    }
}
