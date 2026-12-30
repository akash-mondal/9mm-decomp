#include "game/CustomEmitterHandle.h"
#include "vox/Handle.h"
#include "vox/Handlable.h"
#include "functions.h"
#include "globals.h"
#include "game/VoxSoundManager.h"
#include "game/CMemoryStream.h"
#include "game/SoundStateManager.h"
#include "vox/DataSourceInfoXML.h"
#include "vox/VoxEngine.h"
#include "game/CGameSettings.h"
#include "vox/DataHandle.h"
#include "vox/EmitterHandle.h"
#include "vox/EmitterInfoXML.h"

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

CustomEmitterHandle::~CustomEmitterHandle()
{
}

DEFINED_IN_HEADER(void vox::Handle::SetTimeStamp(unsigned int value, unsigned int value2)
{
    m_unk_C = value;
    m_unk_10 = value2;
})

DEFINED_IN_HEADER(void vox::Handle::GetTimeStamp(unsigned int &value, unsigned int &value2) const
{
    value = m_unk_C;
    value2 = m_unk_10;
})

DEFINED_IN_HEADER(vox::Handlable *vox::Handle::GetObjectPointer() const
{
    return m_objectPointer;
})

void VoxSoundManager::Load(CMemoryStream* stream)
{
    SoundStateManager::GetInstance()->Reset();
    StopAllSounds(0);

    while (true) {
        int soundUid = stream->ReadInt();
        if (soundUid == -1) {
            break;
        }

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
            SetPlayCursorByHandleId(info.m_unk_4, -1, cursor);
            if (!musicState.empty()) {
                SetInteractiveMusicState(info.m_unk_4, musicState.c_str());
            }
        }
    }

    m_voxEngine->PauseAllEmitters(0xffffffff, 0.1f);
    m_unk_B1 = false;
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

void VoxSoundManager::Update(int value)
{
    value = m_unk_AC - value;
    m_unk_AC = value;
    CGameSettings **gameSettings = static_cast<CGameSettings **>(&CGameSettings::Singleton);
    if (value >= 0 || m_unk_B0) {
        return;
    }
    int number = m_unk_A4;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    SetMusicVolume((*gameSettings)->m_unk_38, static_cast<float>(number));
    m_unk_B0 = 1;
}

void VoxSoundManager::PauseAllSounds()
{
    m_voxEngine->PauseAllEmitters(0xffffffff, 0.1f);
}

void VoxSoundManager::Resume(const char *text)
{
    ResumeByHandleId(text, -1, 0.0f);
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

void VoxSoundManager::ResumeAllSounds()
{
    m_voxEngine->ResumeAllEmitters(0xffffffff, 0.1f);
    m_unk_B1 = 1;
}

void VoxSoundManager::Stop(const char *text, int value)
{
    StopByHandleId(text, -1, value);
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

void VoxSoundManager::SetPlayCursor(const char *text, float value)
{
    SetPlayCursorByHandleId(text, -1, value);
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

void VoxSoundManager::SetListenerPos(const glitch::core::vector3df &vector3df2, const glitch::core::vector3df &vector3df3, const glitch::core::vector3df &vector3df4)
{
    m_unk_6C.X = vector3df2.X;
    m_unk_6C.Y = vector3df2.Y;
    m_unk_6C.Z = vector3df2.Z;
    m_voxEngine->Set3DListenerPosition(vector3df2.X, vector3df2.Y, vector3df2.Z);
    m_voxEngine->Set3DListenerOrientation(vector3df3.X, vector3df3.Y, vector3df3.Z, vector3df4.X, vector3df4.Y, vector3df4.Z);
}

void VoxSoundManager::SetMasterVolume(float value, float value2)
{
    m_voxEngine->SetMasterGain(value, value2);
}

float VoxSoundManager::GetPlayCursor(const char *text)
{
    return GetPlayCursorByHandleId(text, -1);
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

bool VoxSoundManager::IsPlaying(const char *text)
{
    return IsPlayingByHandleId(text, -1);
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
