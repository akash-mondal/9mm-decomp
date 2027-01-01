#include "glitch/ps/PSConstants.h"
#include "game/CBulletTime.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/MpManager.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/IVideoDriver.h"
#include <stdio.h>
#include <string>

#define BULLET_TIME_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/BulletTime.cpp"

bool IsHighGraphicsDevice();

namespace {

enum State { INACTIVE, STARTING, ACTIVE, STOPPING };

const int FULL_CHARGE = 9500;
const int TRANSITION_TIME = 400;
const int HALF_TRANSITION_TIME = 200;
const float HALF_DESATURATION = 0.4f;
const int BULLET_TIME_EFFECT = 6;
const int ALL_VOICES = -1;

const char *bullet_time_begin = "sfx_slow_motion_in";
const char *bullet_time_end = "sfx_slow_motion_out";

FORCE_INLINE float interpolate(float from, float to, float ratio)
{
    return ratio * (to - from) + from;
}

FORCE_INLINE int limit(int value, int low, int high)
{
    return value > high ? high : (value < low ? low : value);
}

}

static const std::string SFX_WITH_NO_PITCH_CHANGE[] = {
    "m_crackhouse_rooftop_action",
    "m_urban_final_boss",
    "m_police_station_radio1",
    "m_police_station_cutscene_arrest_room",
    "m_police_station_cutscene_dead_guard",
    "m_family_reunion_cutscene_restaurant",
    "m_family_reunion_cutscene_restaurant_QTE",
    "m_family_reunion_cutscene_car_attack",
    "m_mexico",
    "m_mexico_cutscene_village",
    "m_family_reunion_metal_bridge_QTE",
    "vfx_level1_Kannon_14",
    "vfx_level1_Kannon_15",
    "vfx_level1_Kannon_16",
    "sfx_qte_family_reunion_success",
    "vfx_qte_family_reunion_success",
    "sfx_qte_family_reunion_bridge_success",
    "sfx_qte_family_reunion_bridge_fail_1",
    "sfx_qte_family_reunion_bridge_fail_2",
    "vfx_qte_family_reunion_bridge_success",
    "sfx_police_station_cutscene_arrest_room",
    "vfx_police_station_cutscene_arrest_room",
    "vfx_level10_Spalina_5",
    "vfx_level10_Spalina_6",
    "vfx_level10_Spalina_16",
    "vfx_level10_Spalina_18",
    "vfx_level10_Spalina_22",
    "vfx_level10_Spalina_25",
    "vfx_level10_Spalina_28",
    "vfx_level10_Spalina_43",
    "vfx_level10_Spalina_44",
    "vfx_level10_Spalina_45",
    "vfx_level10_Spalina_46",
    "vfx_level10_Spalina_48",
    "vfx_level10_Spalina_50",
    "vfx_level10_Spalina_52",
    "vfx_level10_Spalina_54",
    "vfx_level10_Spalina_55",
    "vfx_level10_Kannon_15",
    "vfx_level10_Kannon_20",
    "vfx_level10_Kannon_24",
    "vfx_level10_Kannon_26",
    "vfx_level10_Kannon_30",
};

static const std::string SFX_THAT_FORBID_BT_SFX[] = {
    "m_crackhouse_rooftop_action",
    "m_urban_final_boss",
    "m_police_station_cutscene_arrest_room",
    "m_urban_cutscene_boss_gets_arrested",
    "m_police_station_cutscene_dead_guard",
    "m_family_reunion_cutscene_restaurant",
    "m_mexico_cutscene_village",
    "m_family_reunion_metal_bridge_QTE",
};

static const std::string SFX_THAT_FORBID_BT_SFX_WHEN_WATCHING_CINEMATIC = "m_mexico";

CBulletTime *CBulletTime::Singleton = 0;

float CBulletTime::GetTimeFactor()
{
    return m_timeFactor;
}

int CBulletTime::GetMaximumCharge()
{
    return m_maximumCharge;
}

int CBulletTime::GetCurrentCharge()
{
    return m_currentCharge;
}

int CBulletTime::GetTimeDelta()
{
    return m_timeDelta;
}

int CBulletTime::GetPlayTime()
{
    return m_playTime;
}

bool CBulletTime::IsActive()
{
    return m_unk_51 && (m_unk_0 == STARTING || m_unk_0 == ACTIVE);
}

void CBulletTime::AddCharge(int amount)
{
    int charge = m_unk_38;
    charge += amount;
    m_unk_38 = charge;
    m_unk_38 = limit(m_unk_38, 0, m_maximumCharge);
}

void CBulletTime::Reset()
{
    m_unk_0 = INACTIVE;
    m_unk_4 = 0;
    m_unk_38 = FULL_CHARGE;
    m_currentCharge = FULL_CHARGE;
    m_flashCharacter.GotoFrame(0, false);
    m_flashCharacter.SetVisible(false);
}

void CBulletTime::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_4C);
    stream->Read(m_playTime);
    stream->Read(m_currentCharge);
    stream->Read(m_unk_38);
    m_timeFactor = 1.0f;
    m_unk_0 = INACTIVE;
}

void CBulletTime::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_4C);
    stream->Write(m_playTime);
    stream->Write(m_currentCharge);
    stream->Write(m_unk_38);
}

CBulletTime::~CBulletTime()
{
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 0x92, BULLET_TIME_FILE);
    Singleton = 0;
}

CBulletTime::CBulletTime()
    : m_unk_0(INACTIVE)
    , m_unk_4(0)
    , m_flashCharacter("glow_slow", false)
    , m_maximumCharge(FULL_CHARGE)
    , m_currentCharge(FULL_CHARGE)
    , m_unk_38(FULL_CHARGE)
    , m_unk_3C(475)
    , m_timeDelta(0)
    , m_playTime(0)
    , m_timeFactor(1.0f)
    , m_unk_4C(0.5f)
    , m_unk_50(true)
    , m_unk_51(true)
    , m_unk_54(0.5f)
    , m_unk_58(0.8f)
{
    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x8b, BULLET_TIME_FILE);
    Singleton = this;
}

bool CBulletTime::SFXThatForbidsBulletTimeSFXIsPlaying() const
{
    bool playing = false;
    for (int i = 1; i != 9; ++i)
        playing = VoxSoundManager::GetInstance()->IsPlaying(SFX_THAT_FORBID_BT_SFX[i - 1].c_str()) || playing;
    if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
        playing = VoxSoundManager::GetInstance()->IsPlaying(SFX_THAT_FORBID_BT_SFX_WHEN_WATCHING_CINEMATIC.c_str()) || playing;
    return playing;
}

void CBulletTime::Activate(bool useCharge)
{
    if (!m_unk_51 || m_unk_0 == ACTIVE || m_unk_0 == STARTING)
        return;

    if (m_unk_0 == STOPPING)
        m_unk_4 = TRANSITION_TIME - m_unk_4;
    else
        m_unk_4 = 0;
    m_unk_0 = STARTING;
    m_unk_50 = useCharge && !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic();

    if (!SFXThatForbidsBulletTimeSFXIsPlaying())
        VoxSoundManager::GetInstance()->Play(bullet_time_begin, glitch::core::vector3df(), 0, false);
    if (!CLevel::GetLevel()->m_unk_70)
        m_flashCharacter.GotoFrame(0, true);
    CGameProgress::GetInstance()->m_trophyManager.OnBulletTimeStart();
}

void CBulletTime::Deactivate()
{
    bool stopping = false;
    if (m_unk_0 == STOPPING)
        stopping = true;
    if (m_unk_0 == INACTIVE || stopping)
        return;

    m_unk_4 = 0;
    m_unk_0 = STOPPING;
    VoxSoundManager::GetInstance()->Stop(bullet_time_begin, 500);
    if (!SFXThatForbidsBulletTimeSFXIsPlaying())
        VoxSoundManager::GetInstance()->Play(bullet_time_end, glitch::core::vector3df(), 0, false);
    CGameProgress::GetInstance()->m_trophyManager.OnBulletTimeEnd();
}

void CBulletTime::SetEnabled(bool enabled)
{
    if (!enabled)
        Deactivate();
    m_unk_51 = enabled;
}

// a macro and not a function: the original contains it three times, each with its own temporaries
#define UPDATE_SOUND_PITCH() \
    do { \
        VoxSoundManager::GetInstance()->SetGroupPitch(m_unk_54 > m_timeFactor ? m_unk_54 : m_timeFactor, "SFX"); \
        VoxSoundManager::GetInstance()->SetGroupPitch(m_unk_54 > m_timeFactor ? m_unk_54 : m_timeFactor, "VFX"); \
        VoxSoundManager::GetInstance()->SetGroupPitch(m_unk_58 > m_timeFactor ? m_unk_58 : m_timeFactor, "MUSIC"); \
        for (int i = 1; i != 44; ++i) \
            VoxSoundManager::GetInstance()->SetPitchByHandleId(SFX_WITH_NO_PITCH_CHANGE[i - 1].c_str(), ALL_VOICES, 1.0f); \
    } while (0)

void CBulletTime::Update(float time)
{
    CLevel *level = CLevel::GetLevel();
    float desaturation;

    switch (m_unk_0) {
    case INACTIVE:
        m_timeFactor = 1.0f;
        m_unk_38 = glitch::core::min_(m_maximumCharge, static_cast<int>(m_unk_38 + m_unk_3C * time / 1000.0f));
        desaturation = 0.0f;
        break;

    case STARTING:
        m_timeFactor = interpolate(1.0f, m_unk_4C, m_unk_4 / 400.0f);
        if (m_unk_50)
            m_unk_38 = glitch::core::max_(static_cast<int>(m_unk_38 - time), 0);
        if (m_unk_4 < HALF_TRANSITION_TIME) {
            desaturation = interpolate(0.0f, 1.0f, m_unk_4 / 200.0f);
        } else if (m_unk_4 < TRANSITION_TIME) {
            desaturation = interpolate(1.0f, HALF_DESATURATION, (m_unk_4 - 200.0f) / 200.0f);
        } else {
            m_timeFactor = m_unk_4C;
            if (m_unk_0 != ACTIVE) {
                m_unk_4 = 0;
                m_unk_0 = ACTIVE;
            }
            desaturation = HALF_DESATURATION;
        }
        UPDATE_SOUND_PITCH();
        break;

    case ACTIVE:
        m_timeFactor = m_unk_4C;
        if (m_unk_50) {
            m_unk_38 = glitch::core::max_(static_cast<int>(m_unk_38 - time), 0);
            if (m_unk_38 == 0 && CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != 4)
                Deactivate();
        }
        UPDATE_SOUND_PITCH();
        desaturation = HALF_DESATURATION;
        break;

    case STOPPING:
        m_timeFactor = interpolate(m_unk_4C, 1.0f, m_unk_4 / 400.0f);
        if (m_unk_4 < HALF_TRANSITION_TIME) {
            desaturation = interpolate(HALF_DESATURATION, 1.0f, m_unk_4 / 200.0f);
        } else if (m_unk_4 < TRANSITION_TIME) {
            desaturation = interpolate(1.0f, 0.0f, (m_unk_4 - 200.0f) / 200.0f);
        } else {
            m_timeFactor = 1.0f;
            m_unk_4 = 0;
            m_unk_0 = INACTIVE;
            desaturation = 0.0f;
        }
        UPDATE_SOUND_PITCH();
        break;

    default:
        desaturation = 0.0f;
        break;
    }

    m_timeDelta = static_cast<int>(glitch::core::max_(1.0f, time * m_timeFactor));
    m_playTime += m_timeDelta;

    if (IsHighGraphicsDevice() && !MpManager::GetInstance()->IsMultiplayerGame()) {
        const bool visible = m_unk_0 != INACTIVE && desaturation != 0.0f;
        if (visible) {
            if (level->m_unk_17C != BULLET_TIME_EFFECT) {
                level->StopPostEffect(false, -1);
                level->StartPostEffect(BULLET_TIME_EFFECT);
            }
            level->SetEffectDesaturateParams(desaturation);
        } else {
            level->StopPostEffect(false, BULLET_TIME_EFFECT);
        }
    }

    if (!level->m_unk_70) {
        m_flashCharacter.SetVisible(m_unk_0 != INACTIVE && m_unk_0 != STOPPING &&
                                    !CLevel::GetLevel()->s_bHideInterface);
    }

    m_unk_4 = static_cast<int>(m_unk_4 + time);
    m_currentCharge = static_cast<int>(m_currentCharge + m_unk_3C * time / 1000.0f);
    m_currentCharge = limit(m_currentCharge, 0, m_unk_38);
}
