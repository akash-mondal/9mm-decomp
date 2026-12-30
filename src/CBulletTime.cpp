#include "glitch/ps/PSConstants.h"
#include "game/CBulletTime.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "game/CMemoryStream.h"
#include <stdio.h>

namespace {

extern const char *bullet_time_begin;
extern const char *bullet_time_end[4];
extern const char *SFX_THAT_FORBID_BT_SFX[8]
    __asm("__ZL22SFX_THAT_FORBID_BT_SFX");
extern const char *SFX_THAT_FORBID_BT_SFX_WHEN_WATCHING_CINEMATIC
    __asm("__ZL46SFX_THAT_FORBID_BT_SFX_WHEN_WATCHING_CINEMATIC");

}

void CBulletTime::SetEnabled(bool enabled)
{
    if (!enabled)
        Deactivate();
    m_unk_51 = enabled;
}

void CBulletTime::Deactivate()
{
    if (!m_unk_0 || m_unk_0 == 3)
        return;

    m_unk_4 = 0;
    m_unk_0 = 3;

    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Stop(bullet_time_begin, 500);

    if (!SFXThatForbidsBulletTimeSFXIsPlaying()) {
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play(bullet_time_end[0], position, 0, false);
    }

    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    }
    CGameProgress::Singleton[0]->m_trophyManager.OnBulletTimeEnd();
}

void CBulletTime::Activate(bool activate)
{
    if (!m_unk_51 || m_unk_0 == 2 || m_unk_0 == 1)
        return;

    if (m_unk_0 == 3)
        m_unk_4 = 400 - m_unk_4;
    else
        m_unk_4 = 0;
    m_unk_0 = 1;

    m_unk_50 = activate &&
        !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic();

    if (!SFXThatForbidsBulletTimeSFXIsPlaying()) {
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play(bullet_time_begin, position, 0, false);
    }

    if (!CLevel::GetLevel()->m_unk_70)
        m_flashCharacter.GotoFrame(0, true);

    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    }
    CGameProgress::Singleton[0]->m_trophyManager.OnBulletTimeStart();
}

bool CBulletTime::SFXThatForbidsBulletTimeSFXIsPlaying() const
{
    bool playing = false;

    for (int index = 1; index < 9; ++index) {
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        if (VoxSoundManager::Singleton->IsPlaying(SFX_THAT_FORBID_BT_SFX[index - 1]))
            playing = true;
    }

    if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
        const char *sound = SFX_THAT_FORBID_BT_SFX_WHEN_WATCHING_CINEMATIC;
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        if (VoxSoundManager::Singleton->IsPlaying(sound))
            playing = true;
    }

    return playing;
}

CBulletTime::CBulletTime()
    : m_unk_0(0)
    , m_unk_4(0)
    , m_flashCharacter("glow_slow", false)
{
    m_maximumCharge = 0x251c;
    m_currentCharge = 0x251c;
    m_unk_38 = 0x251c;
    m_unk_3C = 0x1db;
    m_timeDelta = 0;
    m_playTime = 0;
    m_timeFactor = 1.0f;
    m_unk_4C = 0.5f;
    m_unk_50 = true;
    m_unk_51 = true;
    m_unk_54 = 0.5f;
    m_unk_58 = 0.8f;

    if (Singleton != 0)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x8b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/BulletTime.cpp");
    Singleton = this;
}

CBulletTime::~CBulletTime()
{
    if (Singleton == 0)
        printf("assert %s failed(%d) %s\n", "Singleton", 0x92,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/BulletTime.cpp");
    Singleton = 0;
}

void CBulletTime::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_4C);
    stream->Write(m_playTime);
    stream->Write(m_currentCharge);
    stream->Write(m_unk_38);
}

void CBulletTime::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_4C);
    stream->Read(m_playTime);
    stream->Read(m_currentCharge);
    stream->Read(m_unk_38);
    m_timeFactor = 1.0f;
    m_unk_0 = 0;
}

void CBulletTime::Reset()
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_unk_38 = 0x251c;
    m_currentCharge = 0x251c;
    m_flashCharacter.GotoFrame(0, false);
    m_flashCharacter.SetVisible(false);
}

void CBulletTime::AddCharge(int amount)
{
    m_unk_38 += amount;
    if (m_unk_38 > m_maximumCharge)
        m_unk_38 = m_maximumCharge;
    else if (m_unk_38 < 0)
        m_unk_38 = 0;
}

bool CBulletTime::IsActive()
{
    return m_unk_51 && m_unk_0 >= 1 && m_unk_0 <= 2;
}

int CBulletTime::GetPlayTime()
{
    return m_playTime;
}

int CBulletTime::GetTimeDelta()
{
    return m_timeDelta;
}

int CBulletTime::GetCurrentCharge()
{
    return m_currentCharge;
}

int CBulletTime::GetMaximumCharge()
{
    return m_maximumCharge;
}

float CBulletTime::GetTimeFactor()
{
    return m_timeFactor;
}
