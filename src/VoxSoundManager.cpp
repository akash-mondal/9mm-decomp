#include "glitch/ps/PSConstants.h"
#include "game/CGameSettings.h"

// This file and its own header were compiled with an absolute path, the headers above were not.
#undef SOURCE_ROOT
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"

#include "game/CMemoryStream.h"
#include "game/CustomEmitterHandle.h"
#include "game/SoundStateManager.h"
#include "game/VoxSoundManager.h"
#include "vox/DataHandle.h"
#include "vox/DataSourceInfoXML.h"
#include "vox/EmitterHandle.h"
#include "vox/EmitterInfoXML.h"
#include "vox/FileSystemInterface.h"
#include "vox/FileSystemStdio.h"
#include "vox/FormatTypes.h"
#include "vox/Handlable.h"
#include "vox/Handle.h"
#include "vox/VoxEngine.h"
#include "vox/VoxUtils.h"

void SetResourcePathASCII(char *path, int size);

const char *SOUNDS_NOT_TO_SAVE[] = {
    "m_cutscene_dda_intro",
    "label1",
};

const char *SOUNDS_TO_SAVE[] = {
    "sfx_park_qte_win_part_1",
    "sfx_park_qte_win_part_2",
    "vfx_park_qte_win_part_1",
    "vfx_park_qte_win_part_2",
};

const char *SOUNDS_NOT_TO_STOP_ON_SKIP_CINEMATIC[] = {
    "vfx_level1_Barkley_27",
    "vfx_level1_Kannon_34",
    "m_family_reunion_action",
    "m_family_reunion_action2",
    "m_police_station_radio1",
    "m_police_station_radio1.2",
    "m_urban_cutscene_gang_out_the_door",
    "m_urban_radio1",
    "m_urban_cutscene_conversation_informer_part_two",
    "m_drug_lab_cutscene_diablo_fight",
    "m_park_failed",
    "m_mexico_cutscene_helicopter_QTE",
    "m_urban_cutscene_trapped",
    "m_urban_cutscene_boss_door",
    "vfx_mexico_cutscene_guard",
    "vfx_level5_Kannon_10",
    "vfx_level5_Barkley_9",
    "vfx_police_station_cutscene_shooting_range_part_2",
    "sfx_police_station_cutscene_shooting_range_part_2",
    "vfx_level8_LatinoGangster_2_26",
    "vfx_qte_family_reunion_bridge_success",
    "sfx_qte_family_reunion_bridge_success",
    "vfx_cutscene_family_meeting_climb_wall",
    "sfx_mexico_cutscene_C4",
    "sfx_qte_helicopter_start_loop",
};

static const std::pair<std::string, std::string> SOUNDS_TO_REPLACE_ON_SKIP_CINEMATIC[] = {
    std::make_pair("m_family_reunion_cutscene_restaurant", "m_family_reunion_cutscene_restaurant_QTE"),
};

static const int MAX_EMITTERS = 128;
static const int MAX_PATH_LENGTH = 512;
static const int INTERACTIVE_MUSIC_FORMAT = 4;
static const int SKIPPED_SOUND_FADE_MS = 500;
static const float MS_PER_SECOND = 1000.0f;
static const int END_OF_SOUNDS = -1;

VoxSoundManager *VoxSoundManager::Singleton = NULL;

template <int COUNT>
static inline bool IsInList(const char *(&list)[COUNT], const char *name)
{
    for (int i = 0; i < COUNT; i++) {
        if (strcmp(list[i], name) == 0)
            return true;
    }
    return false;
}

template <int COUNT>
static inline bool IsInList(const char *(&list)[COUNT], const std::string &name)
{
    for (int i = 0; i < COUNT; i++) {
        if (name == list[i])
            return true;
    }
    return false;
}

static inline void InitDataSourceInfo(vox::DataSourceInfoXML &info)
{
    info.m_unk_0 = 0;
    info.m_unk_4 = 0;
    info.m_unk_8 = 0;
    info.m_unk_C = -1;
    info.m_unk_10 = 0;
    info.m_unk_14 = 0;
    info.m_unk_18 = 0;
    info.m_unk_1C = 0;
    info.m_unk_20 = 0;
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

DEFINED_IN_HEADER(CustomEmitterHandle::~CustomEmitterHandle() {})

DEFINED_IN_HEADER(vox::VoxSoundPackXML::VoxSoundPackXML() {})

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
        InitDataSourceInfo(info);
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
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        CustomEmitterHandle emitter(static_cast<const vox::EmitterHandle&>(m_voxEngine->CreateEmitter(dataHandle, info.m_unk_8, 0)));
        switch (info.m_unk_14) {
        case 0:
            m_voxEngine->Set3DEmitterParameteri(emitter, 0, 1);
            m_voxEngine->Set3DEmitterPosition(emitter, 0.0f, 0.0f, 0.0f);
            break;
        case 2:
            m_voxEngine->Set3DEmitterParameteri(emitter, 0, 1);
            // fall through
        case 1:
            m_voxEngine->Set3DEmitterParameterf(emitter, 2, info.m_unk_1C);
            m_voxEngine->Set3DEmitterParameterf(emitter, 1, info.m_unk_20);
            m_voxEngine->Set3DEmitterParameterf(emitter, 3, info.m_unk_24);
            m_voxEngine->Set3DEmitterPosition(emitter, pos.X, pos.Y, pos.Z);
            break;
        }

        m_voxEngine->SetGroup(emitter, info.m_unk_C);
        m_voxEngine->SetPitch(emitter, info.m_unk_38, 0.0f);
        m_voxEngine->SetGain(emitter, info.m_unk_28, 0.0f);
        m_voxEngine->SetDSPEmitterParameter(emitter, 0, const_cast<char *>(info.m_unk_18));
        m_voxEngine->Play(emitter, info.m_unk_10, static_cast<float>(delayMs) * 0.001f);

        if (isMusic) {
            CGameSettings *settings = CGameSettings::GetInstance();
            if (settings->m_unk_38 > m_unk_A8 * info.m_unk_28) {
                SetMusicVolume(m_unk_A8 * settings->m_unk_40, static_cast<float>(m_unk_A4));
                float duration = m_voxEngine->GetDuration(dataHandle);
                m_unk_AC = static_cast<int>(duration * 1000.0f - static_cast<float>(m_unk_A4));
                m_unk_B0 = false;
            }
        }

        return emitter.GetHandleId();
    }
    return -1;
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
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId >= 0 && handleId != emitters[i].GetHandleId())
                continue;
            m_voxEngine->SetPitch(emitters[i], pitch, 0.0f);
        }
    }
}

void VoxSoundManager::SetVolumeByHandleId(const char* soundName, long long handleId, float volume)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId >= 0 && handleId != emitters[i].GetHandleId())
                continue;
            m_voxEngine->SetGain(emitters[i], volume, 0.0f);
        }
    }
}

void VoxSoundManager::SetGroupPitch(float pitch, const char* groupName)
{
    int mask = -1;
    if (m_voxSoundPackXML.GetGroupMask(groupName, mask)) {
        CustomEmitterHandle emitters[MAX_EMITTERS];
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
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId >= 0 && handleId != emitters[i].GetHandleId())
                continue;
            m_voxEngine->Resume(emitters[i], fadeTime);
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
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId >= 0 && handleId != emitters[i].GetHandleId())
                continue;
            m_voxEngine->Stop(emitters[i], fadeSec);
        }
    }
}

void VoxSoundManager::SetSoundPositionByHandleId(const char* soundName, long long handleId,
    const glitch::core::vector3df& pos)
{
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId >= 0 && handleId != emitters[i].GetHandleId())
                continue;
            if (m_voxEngine->IsPlaying(emitters[i])) {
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
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId < 0 || handleId == emitters[i].GetHandleId()) {
                m_voxEngine->SetPlayCursor(emitters[i], cursor);
                return;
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
    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i) {
            if (handleId < 0 || handleId == emitters[i].GetHandleId()) {
                return m_voxEngine->GetPlayCursor(emitters[i]);
            }
        }
    }
    return -1.0f;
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
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        bool playing = false;
        for (int i = 0; i < count; ++i) {
            if (handleId >= 0 && handleId != emitters[i].GetHandleId())
                continue;
            if (m_voxEngine->IsPlaying(emitters[i])) {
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
        CustomEmitterHandle emitters[MAX_EMITTERS];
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

VoxSoundManager::VoxSoundManager()
    : m_voxEngine(NULL)
    , m_unk_68(true)
    , m_unk_69(true)
    , m_unk_6A(true)
    , m_unk_6B(true)
    , m_unk_6C(0.0f, 0.0f, 0.0f)
    , m_unk_94(false)
    , m_unk_A4(25)
    , m_unk_A8(0.3f)
    , m_unk_B0(true)
{
    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 109, SOURCE_ROOT "../../src/IO/Audio/VoxSoundManager.cpp");
    Singleton = this;
    m_voxEngine = vox::VoxEngine::GetVoxEngine();
    m_voxEngine->Initialize();
    m_unk_78 = MAX_EMITTERS;
}

void VoxSoundManager::Init()
{
    char path[MAX_PATH_LENGTH];
    vox::FileSystemInterface *fileSystem = vox::FileSystemInterface::GetInstance();
    SetResourcePathASCII(path, MAX_PATH_LENGTH);
    strcat(path, "/sounds_hi.glza");
    fileSystem->SetArchive(path, true, true, false);
    SetResourcePathASCII(path, MAX_PATH_LENGTH);
    strcat(path, "/soundsInfo.dat");
    fileSystem->OpenFile(path, static_cast<vox::VoxFileAccessMode>(6));
    if (m_voxSoundPackXML.LoadXML("COP_STORY_VOX_SDD_NEW.xml"))
        InitBanks();
}

bool VoxSoundManager::InitBanks()
{
    const int bankCount = m_voxSoundPackXML.m_unk_18.size();
    int threshold = 0;
    int maxPlaying = 0;
    vox::PriorityBankBehavior behavior;
    for (int i = 1; i < bankCount; i++) {
        if (!m_voxSoundPackXML.GetBankInfo(i, threshold, maxPlaying, behavior))
            return false;
        m_voxEngine->SetPriorityBank(i, threshold, maxPlaying, behavior);
    }
    return true;
}

bool VoxSoundManager::LoadDataSourceFromUID(vox::DataHandle &data, int soundUid)
{
    int streamType;
    int bank;
    const char *path;
    vox::FormatTypes format;
    vox::VoxSourceLoadingFlags flags;
    if (!m_voxSoundPackXML.GetDataSourceInfo(soundUid, path, format, streamType, bank, flags))
        return false;

    data = vox::VoxUtils::LoadDataSourceFromFileEx(path, format.m_unk_0, flags, streamType);
    m_voxEngine->SetPriorityBankId(data, bank);
    m_voxEngine->SetUid(data, soundUid);
    return true;
}

bool VoxSoundManager::GetDataHandle(vox::DataHandle &data, int soundUid)
{
    std::map<int, vox::DataHandle>::iterator it = m_unk_7C.find(soundUid);
    vox::DataHandle *handle;
    if (it != m_unk_7C.end()) {
        handle = &it->second;
    } else {
        if (!LoadDataSourceFromUID(data, soundUid))
            return false;
        it = m_unk_7C.insert(std::pair<int, vox::DataHandle>(soundUid, data)).first;
        handle = &it->second;
    }
    data = *handle;
    return true;
}

void VoxSoundManager::SetMusicVolume(float volume, float fadeMs)
{
    int groupMask = 0;
    m_voxSoundPackXML.GetGroupMask("MUSIC", groupMask);
    m_voxEngine->SetGroupGain(groupMask, volume, fadeMs / MS_PER_SECOND);
}

void VoxSoundManager::SetVFXVolume(float volume, float fadeTime)
{
    int groupMask = 0;
    m_voxSoundPackXML.GetGroupMask("VFX", groupMask);
    m_voxEngine->SetGroupGain(groupMask, volume, fadeTime);
}

void VoxSoundManager::SetSFXVolume(float volume, float fadeTime)
{
    int groupMask = 0;
    m_voxSoundPackXML.GetGroupMask("SFX", groupMask);
    m_voxEngine->SetGroupGain(groupMask, volume, fadeTime);
}

void VoxSoundManager::StopMusic(float fadeMs)
{
    int groupMask = 0;
    m_voxSoundPackXML.GetGroupMask("MUSIC", groupMask);
    m_voxEngine->StopAllEmitters(groupMask, fadeMs / MS_PER_SECOND);
}

void VoxSoundManager::StopAllSounds(int fadeMs)
{
    m_voxEngine->StopAllEmitters(0xffffffff, fadeMs / MS_PER_SECOND);
    m_unk_7C.clear();
}

long long VoxSoundManager::PlayEvent(const char *eventName, const glitch::core::vector3df &position, int delayMs)
{
    int soundUid;
    if (!m_voxSoundPackXML.GetEventSoundUid(eventName, soundUid))
        return -1;
    return Play(soundUid, position, delayMs, false);
}

long long VoxSoundManager::Play(const char *soundName, const glitch::core::vector3df &position, int delayMs, bool isMusic)
{
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (soundUid < 0)
        return -1;
    if (m_unk_94)
        m_unk_98.push_back(soundName);
    return Play(soundUid, position, delayMs, isMusic);
}

void VoxSoundManager::SetInteractiveMusicState(const char *soundName, const char *state)
{
    SoundStateManager::GetInstance()->OnInteractiveMusicStateChange(soundName, state);

    vox::DataHandle dataHandle;
    int soundUid = m_voxSoundPackXML.GetSoundUid(soundName);
    if (GetDataHandle(dataHandle, soundUid) && m_voxEngine->IsReady(dataHandle)) {
        CustomEmitterHandle emitters[MAX_EMITTERS];
        int count = m_voxEngine->GetEmitterHandles(dataHandle, emitters, m_unk_78);
        for (int i = 0; i < count; ++i)
            m_voxEngine->SetInteractiveMusicState(emitters[i], state);
    }
}

void VoxSoundManager::Save(CMemoryStream *stream)
{
    CustomEmitterHandle emitters[MAX_EMITTERS];
    int count = m_voxEngine->GetAllEmitters(emitters, m_unk_78);
    int musicMask = 0;
    m_voxSoundPackXML.GetGroupMask("MUSIC", musicMask);

    std::set<std::string> savedSounds;
    for (int i = 0; i != count; i++) {
        if (!m_voxEngine->IsPlaying(emitters[i]))
            continue;

        vox::DataHandle dataHandle = m_voxEngine->GetData(emitters[i]);
        int soundUid = m_voxEngine->GetUid(dataHandle);
        vox::DataSourceInfoXML info;
        InitDataSourceInfo(info);
        m_voxSoundPackXML.GetDataSourceInfo(soundUid, info);
        vox::EmitterInfoXML emitterInfo;
        InitEmitterInfo(emitterInfo);
        m_voxSoundPackXML.GetEmitterInfo(soundUid, emitterInfo);

        const bool isMusic = (musicMask >> info.m_unk_10) & 1;
        if ((!isMusic || IsInList(SOUNDS_NOT_TO_SAVE, info.m_unk_4)) && !IsInList(SOUNDS_TO_SAVE, info.m_unk_4))
            continue;
        if (savedSounds.find(info.m_unk_4) != savedSounds.end())
            continue;
        savedSounds.insert(info.m_unk_4);

        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        m_voxEngine->Get3DEmitterPosition(emitters[i], position.X, position.Y, position.Z);
        float cursor = m_voxEngine->GetPlayCursor(emitters[i]);
        std::string musicState = info.m_unk_C == INTERACTIVE_MUSIC_FORMAT ? SoundStateManager::GetInstance()->GetInteractiveMusicState(info.m_unk_4) : "";

        stream->WriteInt(soundUid);
        stream->Write(position);
        stream->WriteFloat(cursor);
        stream->WriteString(musicState.c_str());
    }
    stream->WriteInt(END_OF_SOUNDS);
}

void VoxSoundManager::OnStartCinematic()
{
    m_unk_98.clear();
    m_unk_94 = true;
}

void VoxSoundManager::OnSkipCinematic()
{
    m_unk_94 = false;
    for (int i = 0; i != m_unk_98.size(); i++) {
        bool found = false;
        for (int j = 0; j != 1; j++) {
            if (m_unk_98[i] == SOUNDS_TO_REPLACE_ON_SKIP_CINEMATIC[j].first) {
                StopByHandleId(m_unk_98[i].c_str(), -1, 0);
                Play(SOUNDS_TO_REPLACE_ON_SKIP_CINEMATIC[j].second.c_str(), glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                found = true;
                break;
            }
        }
        if (found)
            continue;
        for (int j = 1; j != 26; j++) {
            if (m_unk_98[i] == SOUNDS_NOT_TO_STOP_ON_SKIP_CINEMATIC[j - 1]) {
                found = true;
                break;
            }
        }
        if (!found)
            StopByHandleId(m_unk_98[i].c_str(), -1, SKIPPED_SOUND_FADE_MS);
    }
}

void VoxSoundManager::OnStopCinematic()
{
    OnSkipCinematic();
    m_unk_98.clear();
    m_unk_94 = false;
}
