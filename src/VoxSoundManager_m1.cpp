#include "game/VoxSoundManager.h"
#include "vox/DataHandle.h"
#include "vox/EmitterHandle.h"
#include "vox/VoxEngine.h"

static inline long long GetEmitterHandleId(const vox::EmitterHandle& h)
{
    return (static_cast<long long>(h.m_unk_8) << 32) | static_cast<unsigned int>(h.m_id);
}

bool VoxSoundManager::IsPlaying(int soundUid)
{
    vox::DataHandle dataHandle;
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        bool playing = false;
        for (int i = 0; i < count; ++i) {
            if (m_voxEngine->IsPlaying(emitters[i])) {
                playing = true;
            }
        }
        return playing;
    }
    return false;
}

bool VoxSoundManager::IsPlayingByHandleId(const char* soundName, long long handleId)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        bool playing = false;
        for (int i = 0; i < count; ++i) {
            if ((handleId < 0 || handleId == GetEmitterHandleId(emitters[i])) && m_voxEngine->IsPlaying(emitters[i])) {
                playing = true;
            }
        }
        return playing;
    }
    return false;
}

float VoxSoundManager::GetPlayCursorByHandleId(const char* soundName, long long handleId)
{
    float result = -1.0f;
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId < 0 || handleId == GetEmitterHandleId(emitters[i])) {
                result = m_voxEngine->GetPlayCursor(emitters[i]);
                break;
            }
        }
    }
    return result;
}

void VoxSoundManager::SetPlayCursorByHandleId(const char* soundName, long long handleId, float cursor)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId < 0 || handleId == GetEmitterHandleId(emitters[i])) {
                m_voxEngine->SetPlayCursor(emitters[i], cursor);
                break;
            }
        }
    }
}

void VoxSoundManager::SetSoundPositionByHandleId(const char* soundName, long long handleId,
    const glitch::core::vector3df& pos)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if ((handleId < 0 || handleId == GetEmitterHandleId(emitters[i])) && m_voxEngine->IsPlaying(emitters[i])) {
                m_voxEngine->Set3DEmitterPosition(emitters[i], pos.X, pos.Y, pos.Z);
            }
        }
    }
}

void VoxSoundManager::StopByHandleId(const char* soundName, long long handleId, int fadeMs)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        float fadeSec = static_cast<float>(fadeMs) / 1000.0f;
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId < 0 || handleId == GetEmitterHandleId(emitters[i])) {
                m_voxEngine->Stop(emitters[i], fadeSec);
            }
        }
    }
}
