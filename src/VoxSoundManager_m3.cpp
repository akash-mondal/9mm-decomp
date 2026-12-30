#include "game/VoxSoundManager.h"
#include "game/CMemoryStream.h"
#include "game/SoundStateManager.h"
#include "vox/DataSourceInfoXML.h"
#include "vox/VoxEngine.h"

void VoxSoundManager::Load(CMemoryStream* stream)
{
    SoundStateManager* soundState = reinterpret_cast<SoundStateManager*>(SoundStateManager::GetInstance());
    soundState->Reset();
    StopAllSounds(0);

    for (int soundUid = stream->ReadInt(); soundUid != -1; soundUid = stream->ReadInt()) {
        glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };
        std::string musicState;
        stream->Read(pos);
        float cursor = stream->ReadFloat();
        musicState = stream->ReadString();

        vox::DataSourceInfoXML info;
        info.m_unk_0 = 0;
        info.m_unk_4 = 0;
        info.m_unk_8 = 0;
        info.m_unk_C = -1;
        info.m_unk_10 = 0;
        info.m_unk_14 = 0;
        info.m_unk_18 = 0;
        info.m_unk_1C = 0;
        info.m_unk_20 = 0;
        m_voxSoundPackXML.GetDataSourceInfo(soundUid, info);

        if (!IsPlaying(soundUid)) {
            Play(soundUid, pos, 0, false);
            const char* name = reinterpret_cast<const char*>(info.m_unk_4);
            SetPlayCursorByHandleId(name, -1, cursor);
            if (!musicState.empty()) {
                SetInteractiveMusicState(name, musicState.c_str());
            }
        }
    }

    m_voxEngine->PauseAllEmitters(0xffffffff, 0.1f);
    m_unk_B1 = false;
}
