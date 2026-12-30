#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CSoldierAIComponent.h"
#include "game/CTrophyManager.h"
#include "game/CUpgradesManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/GS_Loading.h"
#include "game/MpManager.h"
#include "game/PostEffects.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/SAllocator.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

namespace Menus {
void MakeSingleplayerSummary();
}

extern const char **GetLevelInfoSP(int level);

static const int LAST_SP_LEVEL = 11;

static inline void assertSingleton(const void *singleton, const char *file, int line)
{
    if (!singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", line, file);
}

static inline CGameProgress *getGameProgress()
{
    assertSingleton(CGameProgress::Singleton[0], "../../src/GameProgress.h", 27);
    return CGameProgress::Singleton[0];
}

static inline CGameSettings *getGameSettings()
{
    assertSingleton(CGameSettings::Singleton, "../../src/GameSettings.h", 53);
    return CGameSettings::Singleton;
}

static inline CZonesManager *getZonesManager()
{
    assertSingleton(CZonesManager::Singleton, "../../src/Gameplay/Core/Zones/ZonesManager.h", 86);
    return CZonesManager::Singleton;
}

static inline VoxSoundManager *getSoundManager()
{
    assertSingleton(VoxSoundManager::Singleton, "../../src/IO/Audio/VoxSoundManager.h", 61);
    return VoxSoundManager::Singleton;
}

static inline MpManager *getMpManager()
{
    assertSingleton(MpManager::Singleton, "../../src/MultiplayerManager/MpManager.h", 110);
    return MpManager::Singleton;
}

void CLevel::ProecessEndLevelRequest()
{
    if (!m_unk_168)
        return;
    m_unk_168 = false;

    if (m_unk_6C != "us_level_004.lvc")
        getSoundManager()->StopAllSounds(100);

    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(false);
    m_fingerSlideTrace.Reset();

    CZonesManager *zones = getZonesManager();
    for (std::vector<CZone *>::iterator zone = zones->m_unk_24.begin(); zone != zones->m_unk_24.end(); ++zone)
    {
        std::vector<CGameObject *> &objects = (*zone)->m_unk_54;
        for (std::vector<CGameObject *>::iterator object = objects.begin(); object != objects.end(); ++object)
        {
            if ((*object)->m_unk_F0)
                (*object)->m_unk_F0->EnableAutomat(false);
        }
    }

    const bool levelWon = m_unk_169;
    if (!levelWon)
    {
        getGameProgress()->m_trophyManager.OnSpLevelFail();
        FailLevel();
        return;
    }

    CGameProgress *progress = getGameProgress();
    progress->m_upgradesManager.GiveRewardLevelWin(progress->m_unk_0);
    getGameProgress()->m_trophyManager.OnSpLevelSuccess();
    getGameProgress()->UpdateNextLevelStartingWeapons();
    if (m_unk_6C == "final_battle.lvc")
        getGameSettings()->m_unk_5D = true;
    getGameSettings()->IncreaseCompletedLevelsCounter();
    Menus::MakeSingleplayerSummary();
    FlashManager::GetInstance()->PushMenu("IgmSummaryScreen", false);
}

void CLevel::UpdatePostEffect_Hurt(float elapsed, bool strong)
{
    static float k_totalTime = strong ? 1.5f : 0.5f;
    static float k_minAmplitude = strong ? 0.001f : 0.002f;
    static float k_maxAmplitude = strong ? 0.01f : 0.008f;

    if (elapsed == 0.0f)
        m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_1);

    PostEffects::EffectParamRadialBlur *blur = static_cast<PostEffects::EffectParamRadialBlur *>(m_postEffects->m_unk_C[1]);
    float amplitude = k_maxAmplitude * sin(double(elapsed / k_totalTime * 3.1415927f));
    blur->m_unk_8.X = amplitude;
    blur->m_unk_8.Y = amplitude;

    if (elapsed >= k_totalTime && m_postEffects)
    {
        m_unk_184 = 0;
        m_unk_188 = 0;
        m_unk_17C = -1;
        m_postEffects->DesactivateEffect();
    }
}

void CLevel::StartNextLevel()
{
    const int level = Application::GetInstance()->GetLevelIndexSP(m_unk_6C.c_str());

    MpManager *multiplayer = getMpManager();
    if ((multiplayer && multiplayer->IsMultiplayerGame()) || level == -1)
    {
        QuitToMainMenu(false);
        return;
    }

    Application::GetInstance()->DeleteSaveGame();

    const int nextLevel = level + 1;
    if (level < 0 || nextLevel > LAST_SP_LEVEL)
    {
        getGameProgress()->m_unk_4 = 0;
        getGameProgress()->Save();
        GS_FlashMainMenu::s_showCredits = true;
        QuitToMainMenu(true);
        return;
    }

    GS_Loading *loading = new GS_Loading();
    loading->m_unk_18 = *GetLevelInfoSP(nextLevel);

    getGameProgress()->pad_9[level] = true;
    getGameProgress()->m_unk_0 = nextLevel;
    getGameProgress()->m_unk_4 = 0;
    getGameProgress()->Save();
    getGameProgress()->m_trophyManager.OnSpLevelStart();
    getGameProgress()->m_upgradesManager.m_armorManager->ActivateArmor(1);

    FlashManager::GetInstance()->PopAll();
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    Application::GetInstance()->m_gxStateStack.PushState(loading);
    Application::GetInstance()->m_gxStateStack.ResetTouch();
}

void CLevel::SetZoneGroup(int groupIndex, bool reload, bool reloadArgument)
{
    if (groupIndex == m_unk_334 || groupIndex < 0 || unsigned(groupIndex) >= m_unk_360.size())
        return;
    m_unk_334 = groupIndex;

    std::vector<int> &group = m_unk_360[groupIndex];

    // zones to unload: loaded now, not in the new group
    m_unk_348.resize(m_unk_33C.size());
    m_unk_348.resize(std::set_difference(m_unk_33C.begin(), m_unk_33C.end(), group.begin(), group.end(), m_unk_348.begin()) - m_unk_348.begin());

    // zones to load: in the new group, not loaded yet
    m_unk_354.resize(group.size());
    m_unk_354.resize(std::set_difference(group.begin(), group.end(), m_unk_33C.begin(), m_unk_33C.end(), m_unk_354.begin()) - m_unk_354.begin());

    if (reload)
        ReloadRequest(reloadArgument);
}
