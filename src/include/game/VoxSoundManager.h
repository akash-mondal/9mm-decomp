#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "vox/VoxSoundPackXML.h"

// size 0xB4
struct VoxSoundManager {
    VoxSoundManager(); // 0x6fa94
    bool LoadDataSourceFromUID(vox::DataHandle &, int); // 0x6cf26
    bool GetDataHandle(vox::DataHandle &, int); // 0x6d008
    bool InitBanks(); // 0x6d10a
    bool IsPlaying(int); // 0x6d1a0
    bool IsPlayingByHandleId(const char *, long long); // 0x6d33c
    bool IsPlaying(const char *); // 0x6d538
    float GetPlayCursorByHandleId(const char *, long long); // 0x6d566
    float GetPlayCursor(const char *); // 0x6d754
    void SetMusicVolume(float, float); // 0x6d77e
    void SetVFXVolume(float, float); // 0x6d7da
    void SetSFXVolume(float, float); // 0x6d82a
    void SetMasterVolume(float, float); // 0x6d87a
    void SetListenerPos(const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x6d88c
    void SetPlayCursorByHandleId(const char *, long long, float); // 0x6d914
    void SetPlayCursor(const char *, float); // 0x6db0a
    void SetSoundPositionByHandleId(const char *, long long, const glitch::core::vector3df &); // 0x6db3c
    void StopMusic(float); // 0x6dd46
    void StopAllSounds(int); // 0x6dd9c
    void StopByHandleId(const char *, long long, int); // 0x6de0c
    void Stop(const char *, int); // 0x6dffc
    void ResumeAllSounds(); // 0x6e02e
    void ResumeByHandleId(const char *, long long, float); // 0x6e060
    void Resume(const char *); // 0x6e238
    void PauseAllSounds(); // 0x6e26a
    void Update(int); // 0x6e290
    void SetGroupPitch(float, const char *); // 0x6e322
    void SetVolumeByHandleId(const char *, long long, float); // 0x6e482
    void SetPitchByHandleId(const char *, long long, float); // 0x6e662
    bool SoundIs3D(const char *); // 0x6e842
    long long Play(int, const glitch::core::vector3df &, int, bool); // 0x6e9aa
    long long PlayEvent(const char *, const glitch::core::vector3df &, int); // 0x6ee2e
    void Init(); // 0x6ee92
    void SetInteractiveMusicState(const char *, const char *); // 0x6effc
    void Load(CMemoryStream *); // 0x6f248
    void Save(CMemoryStream *); // 0x6f42e
    void OnStartCinematic(); // 0x6fbd2
    long long Play(const char *, const glitch::core::vector3df &, int, bool); // 0x6fc34
    void OnSkipCinematic(); // 0x6fd16
    void OnStopCinematic(); // 0x6fe3e

    static VoxSoundManager *Singleton; // 0x516824
    static VoxSoundManager *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, SOURCE_ROOT "../../src/IO/Audio/VoxSoundManager.h");
        return Singleton;
    }

    vox::VoxEngine *m_voxEngine; // +0x0
    char pad_4[4]; // +0x4
    vox::VoxSoundPackXML m_voxSoundPackXML; // +0x8
    bool m_unk_68; // +0x68
    bool m_unk_69; // +0x69
    bool m_unk_6A; // +0x6A
    bool m_unk_6B; // +0x6B
    glitch::core::vector3df m_unk_6C; // +0x6C
    int m_unk_78; // +0x78
    std::map<int, vox::DataHandle> m_unk_7C; // +0x7C
    bool m_unk_94; // +0x94
    std::vector<std::string> m_unk_98; // +0x98
    int m_unk_A4; // +0xA4
    float m_unk_A8; // +0xA8
    int m_unk_AC; // +0xAC
    bool m_unk_B0; // +0xB0
    bool m_unk_B1; // +0xB1
};
SIZE_IS(VoxSoundManager, 0xB4);
AT(VoxSoundManager, m_voxEngine, 0x0);
AT(VoxSoundManager, m_unk_7C, 0x7C);
AT(VoxSoundManager, m_unk_B1, 0xB1);
