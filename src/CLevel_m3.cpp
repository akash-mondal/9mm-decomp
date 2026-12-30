#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CAIController.h"
#include "game/CBulletTime.h"
#include "game/CCameraShaker.h"
#include "game/CCollisionManager.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CTargetableComponent.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/DroppableItemsManager.h"
#include "game/EventManager.h"
#include "game/FingerSlideTrace.h"
#include "game/FlashManager.h"
#include "game/GS_InGameMenuFlash.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/PickupManager.h"
#include "game/PlayerComponent.h"
#include "game/TTarget.h"
#include <algorithm>
#include <cstdio>

struct SceneMgrClearLike
{
    void *vtable;
};

struct FileSysLike
{
    void *vtable;
};

struct DeviceLikeCLevel
{
    char pad_0[0x10];
    SceneMgrClearLike *sceneMgr;
    char pad_14[0x20];
    FileSysLike *fileSys;
};

struct TimerLike
{
    void *vtable;
};

extern DeviceLikeCLevel *g_device;
extern TimerLike *g_005146b0;
extern EventManager *g_005146e0;
extern CGameObject *g_00514758;
extern void IGPSendGameInfo(bool);
extern float g_0051474c;

static inline Menus::HudState *getHud()
{
    return static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
}

static inline void resetTarget(TTarget &t)
{
    t.m_unk_0 = 0;
    t.m_unk_4 = 3.4028235e+38f;
    t.m_unk_8 = 0;
    t.m_unk_C = 0;
    t.m_unk_10 = 0;
    t.m_unk_14 = 0.0f;
    t.m_unk_18 = 0.0f;
    t.m_unk_1C = 0.0f;
    t.m_unk_38 = 1.0f;
    t.m_unk_3C = 1.0f;
    t.m_unk_44 = -1.0f;
    t.m_unk_48 = 0;
    t.m_collisionBody = 0;
}

bool CLevel::GetTargetHitByRay(TTarget &enemyHit, TTarget &friendHit, const Capsule &ray,
                               const CGameObject *ignoreObj, bool flag, int team)
{
    resetTarget(enemyHit);
    resetTarget(friendHit);

    if (CZonesManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");

    std::vector<CZone *> &zones = CZonesManager::Singleton->m_unk_24;
    for (unsigned int i = 0; i < zones.size(); ++i)
    {
        CZone *zone = zones[i];
        if (zone->m_unk_8C >= 1)
        {
            for (unsigned int j = 0; j < zone->m_unk_54.size(); ++j)
            {
                CGameObject *obj = zone->m_unk_54[j];
                if (obj == ignoreObj)
                    continue;

                if (obj->m_destroyableComponent && !obj->m_targetableComponent->IsNonHumanEnemy())
                    continue;

                if (MpManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
                TTarget *outTarget = &enemyHit;
                if (MpManager::Singleton->IsMultiplayerGame())
                {
                    if (MpManager::Singleton == 0)
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
                    if (MpManager::Singleton->IsTeamGame())
                    {
                        if (MpManager::Singleton == 0)
                            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
                        MpPlayer *mp = MpManager::Singleton->GetMpPlayer(obj);
                        if (mp && mp->m_unk_18 == team)
                        {
                            outTarget = &friendHit;
                            obj->CheckCollisionWithRay(ray, *outTarget, false);
                            continue;
                        }
                    }
                }

                if (!obj->IsTargetable() || !obj->IsTargetVisible() || !obj->IsVisible() || obj->IsDead())
                    continue;

                obj->CheckCollisionWithRay(ray, *outTarget, false);
            }
        }
    }

    return enemyHit.m_unk_0 != 0;
}

void CLevel::OpenIngameMenu()
{
    m_playerComponent->ForceReleaseButtons();
    m_fingerSlideTrace.Reset();

    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->IsMultiplayerGame())
    {
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        MpManager::Singleton->MP_StopMusic();

        if (m_playerComponent->m_unk_180 == 4)
        {
            union { int i; float f; } fov;
            fov.i = CGameCamera::FOV;
            m_gameCamera->SetFovInterpolation(fov.f, 170.0f);
            FlashManager::GetInstance()->SetButtonVisible(0xd, true);
            FlashManager::GetInstance()->SetButtonVisible(0xf, true);
        }
    }

    std::string curMenu = FlashManager::GetInstance()->GetCurrentMenuName();
    if (curMenu.compare("IgmSummaryScreen") != 0 && curMenu.compare("ConfrimForActionMenuState") != 0)
    {
        GS_InGameMenuFlash *menu = new GS_InGameMenuFlash();
        Application::GetInstance()->m_gxStateStack.PushState(menu);
        Application::GetInstance()->m_unk_99 = false;
    }
}

int CLevel::InitLoading(const char *levelName)
{
    if (CBulletTime::Singleton == 0)
    {
        new CBulletTime();
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        if (MpManager::Singleton->IsMultiplayerGame())
        {
            if (CBulletTime::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
            CBulletTime::Singleton->SetEnabled(false);
        }
    }

    int count = LoadRawLvl(levelName);
    m_collisionManager = new CCollisionManager();

    if (CZonesManager::Singleton == 0)
    {
        new CZonesManager();
        if (CZonesManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    }
    m_zonesManager = CZonesManager::Singleton;

    FileSysLike *fs = g_device->fileSys;
    typedef glitch::core::stringc (*GetBaseNameFn)(FileSysLike *, const glitch::core::stringc &, bool);
    glitch::core::stringc inName(levelName);
    m_unk_6C = (*reinterpret_cast<GetBaseNameFn **>(fs))[0x3c / 4](fs, inName, false);
    m_unk_6C.append(".lvc");

    return static_cast<short>(count);
}

void CLevel::SetZoneGroup(int groupIdx, bool reload, bool flag)
{
    if (m_unk_334 == groupIdx || groupIdx < 0 || static_cast<unsigned int>(groupIdx) >= m_unk_360.size())
        return;

    m_unk_334 = groupIdx;
    std::vector<int> &targetGroup = m_unk_360[groupIdx];

    m_unk_348.resize(m_unk_33C.size());
    std::vector<int>::iterator it1 = std::set_difference(
        m_unk_33C.begin(), m_unk_33C.end(),
        targetGroup.begin(), targetGroup.end(),
        m_unk_348.begin());
    m_unk_348.resize(static_cast<unsigned long>(it1 - m_unk_348.begin()));

    m_unk_354.resize(targetGroup.size());
    std::vector<int>::iterator it2 = std::set_difference(
        targetGroup.begin(), targetGroup.end(),
        m_unk_33C.begin(), m_unk_33C.end(),
        m_unk_354.begin());
    m_unk_354.resize(static_cast<unsigned long>(it2 - m_unk_354.begin()));

    if (reload)
        ReloadRequest(flag);
}

void CLevel::ReloadInit()
{
    if (!m_unk_36C.empty())
        printf("assert %s failed(%d) %s\n", "m_reloadTasks.empty()", 0x2c6,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Level/Level_LOAD.cpp");

    for (unsigned int i = 0; i < m_unk_348.size(); ++i)
    {
        if (CZonesManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        CZone *zone = CZonesManager::Singleton->FindZone(m_unk_348[i]);
        if (zone)
        {
            SReloadTask task = {0, zone};
            m_unk_36C.push_back(task);
        }
    }

    std::vector<CZone *> zonesToLoad;
    for (unsigned int i = 0; i < m_unk_354.size(); ++i)
    {
        if (CZonesManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        CZone *zone = CZonesManager::Singleton->FindZone(m_unk_354[i]);
        if (zone)
            zonesToLoad.push_back(zone);
    }

    SceneMgrClearLike *mgr = g_device->sceneMgr;
    typedef void (*ClearFn)(SceneMgrClearLike *);
    (*reinterpret_cast<ClearFn **>(mgr))[0x8c / 4](mgr);

    for (unsigned int i = 0; i < zonesToLoad.size(); ++i)
    {
        SReloadTask task = {1, zonesToLoad[i]};
        m_unk_36C.push_back(task);
    }

    int objCount = LoadRawLvl(m_unk_6C.c_str());
    for (int i = 0; i < objCount; ++i)
    {
        SReloadTask task = {2, 0};
        m_unk_36C.push_back(task);
    }

    for (unsigned int i = 0; i < zonesToLoad.size(); ++i)
    {
        SReloadTask task = {3, zonesToLoad[i]};
        m_unk_36C.push_back(task);
    }

    for (unsigned int i = 0; i < zonesToLoad.size(); ++i)
    {
        SReloadTask task = {3, zonesToLoad[i]};
        m_unk_36C.push_back(task);
    }

    for (unsigned int i = 0; i < zonesToLoad.size(); ++i)
    {
        SReloadTask task = {5, zonesToLoad[i]};
        m_unk_36C.push_back(task);
    }

    for (unsigned int i = 0; i < zonesToLoad.size(); ++i)
    {
        SReloadTask task = {6, zonesToLoad[i]};
        m_unk_36C.push_back(task);
    }

    SReloadTask doneTask = {7, 0};
    m_unk_36C.push_back(doneTask);
}

void CLevel::Init()
{
    if (m_memoryStream)
    {
        delete m_memoryStream;
        m_memoryStream = 0;
    }

    m_pickupManager.Init();
    m_unk_250 = 0;
    m_unk_254 = 15;
    m_unk_1F4 = false;
    m_unk_5C = -1;
    m_unk_394 = 0;
    m_unk_16A = true;
    m_unk_19C = false;
    m_unk_12C[7] = 0;

    if (!CLevel::m_instance->m_unk_70)
    {
        m_weaponManager->OnLevelStart();
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        if (!MpManager::Singleton->IsMultiplayerGame())
        {
            if (CGameProgress::Singleton[0] == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
            CGameProgress::Singleton[0]->AddLevelWeapons();
        }
    }

    CreatePlayers(12);

    typedef void (*SetTimerFn)(TimerLike *, unsigned int, unsigned int);
    (*reinterpret_cast<SetTimerFn **>(g_005146b0))[0x60 / 4](g_005146b0, 0xc7f12000u, 0);

    if (CAIController::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x27, "../../src/Gameplay/Core/AI/AIController.h");
    CAIController::Singleton->Reset();

    if (CZonesManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    CZonesManager::Singleton->Init();

    if (CLuaScriptManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "../../src/Gameplay/Core/Scripts/LuaScript.h");
    CLuaScriptManager::Singleton->Init();

    for (int i = 0; i < GetNoPlayers(); ++i)
    {
        CGameObject *player = GetPlayerWithIndex(i);
        player->Init(0);
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        MpManager *mp = MpManager::Singleton;
        if (mp->m_unk_4514 != mp->m_unk_4510 && !mp->MP_IsPlayerAssigned(i))
        {
            if (MpManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
            CGameObject **players = reinterpret_cast<CGameObject **>(MpManager::Singleton->m_unk_4510);
            players[i]->Enable(false);
        }
    }

    if (m_componentLevelProperties && reinterpret_cast<char *>(m_componentLevelProperties)[0x68])
        CLevel::s_bDebugCol = true;

    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    if (!MpManager::Singleton->IsMultiplayerGame() && !CLevel::m_instance->m_unk_70)
        Application::GetInstance()->Load();

    if (!CLevel::m_instance->m_unk_70)
    {
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        if (!MpManager::Singleton->IsMultiplayerGame())
        {
            int lvlIdx = Application::GetInstance()->GetLevelIndexSP(m_unk_6C.c_str());
            reinterpret_cast<DroppableItemsManager *>(&m_unk_234)->Init(lvlIdx);
        }
    }

    if (CLevel::m_instance->m_unk_70)
    {
        if (g_005146e0 == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        g_005146e0->attach(6, m_gameCamera);
        if (g_005146e0 == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        g_005146e0->attach(5, m_gameCamera);
    }
    else
    {
        getHud()->HideTextHint();
        IGPSendGameInfo(true);
        g_00514758 = 0;
    }

    CCameraShaker::GetInstance()->Reset();
}
