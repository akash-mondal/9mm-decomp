#include "game/VoxSoundManager.h"
#include "game/CGameSettings.h"
#include "game/CustomEmitterHandle.h"
#include "vox/DataHandle.h"
#include "vox/EmitterHandle.h"
#include "vox/EmitterInfoXML.h"
#include "vox/VoxEngine.h"

static inline long long GetEmitterHandleId(const vox::EmitterHandle& h)
{
    return (static_cast<long long>(h.m_unk_8) << 32) | static_cast<unsigned int>(h.m_id);
}

static inline void InitEmitterInfo(vox::EmitterInfoXML& info)
{
    info.m_unk_0 = 0;
    info.m_unk_4 = 0;
    info.m_unk_8 = 0;
    info.m_unk_C = 0;
    info.m_unk_10 = false;
    info.m_unk_14 = 0;
    info.m_unk_18 = 0;
    info.m_unk_1C = 100.0f;
    info.m_unk_20 = 5000.0f;
    info.m_unk_24 = 1.0f;
    info.m_unk_28 = 1.0f;
    info.m_unk_2C = 1.0f;
    info.m_unk_30 = 1.0f;
    info.m_unk_34 = false;
    info.m_unk_38 = 1.0f;
    info.m_unk_3C = 1.0f;
    info.m_unk_40 = 1.0f;
    info.m_unk_44 = false;
    info.m_unk_48 = 0;
    info.m_unk_4C = 0;
}

void VoxSoundManager::ResumeByHandleId(const char* soundName, long long handleId, float fadeTime)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId < 0 || handleId == GetEmitterHandleId(emitters[i])) {
                m_voxEngine->Resume(emitters[i], fadeTime);
            }
        }
    }
}

void VoxSoundManager::SetGroupPitch(float pitch, const char* groupName)
{
    int mask = -1;
    if (m_voxSoundPackXML.GetGroupMask(groupName, mask)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetAllEmitters(emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if ((m_voxEngine->GetGroup(emitters[i]) & mask) != 0 && m_voxEngine->GetPitch(emitters[i]) != pitch) {
                m_voxEngine->SetPitch(emitters[i], pitch, 0.0f);
            }
        }
    }
}

void VoxSoundManager::SetVolumeByHandleId(const char* soundName, long long handleId, float volume)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId < 0 || handleId == GetEmitterHandleId(emitters[i])) {
                m_voxEngine->SetGain(emitters[i], volume, 0.0f);
            }
        }
    }
}

void VoxSoundManager::SetPitchByHandleId(const char* soundName, long long handleId, float pitch)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterHandle emitters[128];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId < 0 || handleId == GetEmitterHandleId(emitters[i])) {
                m_voxEngine->SetPitch(emitters[i], pitch, 0.0f);
            }
        }
    }
}

bool VoxSoundManager::SoundIs3D(const char* soundName)
{
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    vox::DataHandle dataHandle;
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        vox::EmitterInfoXML info;
        InitEmitterInfo(info);
        if (m_voxSoundPackXML.GetEmitterInfo(soundUid, info)) {
            return info.m_unk_14 == 1;
        }
    }
    return false;
}

long long VoxSoundManager::Play(int soundUid, const glitch::core::vector3df& pos, int delayMs, bool isMusic)
{
    vox::EmitterInfoXML info;
    InitEmitterInfo(info);
    if (!m_voxSoundPackXML.GetEmitterInfo(soundUid, info)) {
        return -1;
    }

    vox::DataHandle dataHandle;
    if (!GetDataHandle(dataHandle, soundUid) || !m_voxEngine->IsReady(dataHandle)) {
        return -1;
    }

    CustomEmitterHandle emitter(static_cast<const vox::EmitterHandle&>(m_voxEngine->CreateEmitter(dataHandle, info.m_unk_8, 0)));
    if (info.m_unk_14 == 1) {
        m_voxEngine->Set3DEmitterParameterf(emitter, 2, info.m_unk_1C);
        m_voxEngine->Set3DEmitterParameterf(emitter, 1, info.m_unk_20);
        m_voxEngine->Set3DEmitterParameterf(emitter, 3, info.m_unk_24);
        m_voxEngine->Set3DEmitterPosition(emitter, pos.X, pos.Y, pos.Z);
    } else if (info.m_unk_14 == 2) {
        m_voxEngine->Set3DEmitterParameteri(emitter, 0, 1);
        m_voxEngine->Set3DEmitterParameterf(emitter, 2, info.m_unk_1C);
        m_voxEngine->Set3DEmitterParameterf(emitter, 1, info.m_unk_20);
        m_voxEngine->Set3DEmitterParameterf(emitter, 3, info.m_unk_24);
        m_voxEngine->Set3DEmitterPosition(emitter, pos.X, pos.Y, pos.Z);
    } else if (info.m_unk_14 == 0) {
        m_voxEngine->Set3DEmitterParameteri(emitter, 0, 1);
        m_voxEngine->Set3DEmitterPosition(emitter, 0.0f, 0.0f, 0.0f);
    }

    m_voxEngine->SetGroup(emitter, info.m_unk_C);
    m_voxEngine->SetPitch(emitter, info.m_unk_38, 0.0f);
    m_voxEngine->SetGain(emitter, info.m_unk_28, 0.0f);
    m_voxEngine->SetDSPEmitterParameter(emitter, 0, reinterpret_cast<void*>(info.m_unk_18));
    m_voxEngine->Play(emitter, info.m_unk_10, static_cast<float>(delayMs) * 0.001f);

    if (isMusic) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
        }
        if (m_unk_A8 * info.m_unk_28 < CGameSettings::Singleton->m_unk_38) {
            SetMusicVolume(m_unk_A8 * CGameSettings::Singleton->m_unk_40, static_cast<float>(m_unk_A4));
            float duration = m_voxEngine->GetDuration(dataHandle);
            m_unk_AC = static_cast<int>(duration * 1000.0f - static_cast<float>(m_unk_A4));
            m_unk_B0 = false;
        }
    }

    return GetEmitterHandleId(emitter);
}
