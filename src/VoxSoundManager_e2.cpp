#include "game/VoxSoundManager.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameSettings.h"

void VoxSoundManager::PauseAllSounds()
{
    m_voxEngine->PauseAllEmitters(0xffffffff, 0.1f);
}

void VoxSoundManager::Resume(const char *text)
{
    ResumeByHandleId(text, -1, 0.0f);
}

void VoxSoundManager::ResumeAllSounds()
{
    m_voxEngine->ResumeAllEmitters(0xffffffff, 0.1f);
    m_unk_B1 = 1;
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
