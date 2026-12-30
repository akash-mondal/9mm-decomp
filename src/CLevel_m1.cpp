#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CCollisionManager.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CPlayerBaseComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CTrophyManager.h"
#include "game/CUpgradesManager.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/FingerSlideTrace.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GS_IngameLoading.h"
#include "game/GS_MissionFailed.h"
#include "game/LensFlareSceneNode.h"
#include "game/PickupManager.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/rect.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include <cstdio>

struct SceneManagerCamLike
{
    char pad_0[0xe4];
    glitch::scene::ISceneNode *activeCamera;
};

struct DeviceCamLike
{
    char pad_0[0x1c];
    SceneManagerCamLike *sceneManager;
};

struct ViewportGlobalsLike
{
    char pad_0[0x4c];
    float m_4c;
    char pad_50[4];
    int m_54;
};

extern DeviceCamLike *g_device;
extern ViewportGlobalsLike *g_00514750;
extern int g_ScreenW;
extern int g_ScreenH;

namespace Menus {
extern void MakeSingleplayerSummary();
}

static inline Menus::HudState *getHud()
{
    return static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
}

static inline glitch::core::vector3df zeroVec3()
{
    glitch::core::vector3df v = {0.0f, 0.0f, 0.0f};
    return v;
}

static inline glitch::core::triangle3df zeroTri3()
{
    glitch::core::triangle3df t;
    t.pointA = zeroVec3();
    t.pointB = zeroVec3();
    t.pointC = zeroVec3();
    return t;
}

void CLevel::UpdateLensFlare(int dtMs)
{
    if (!m_lensFlareSceneNode)
        return;

    int targetAlpha = 0;
    glitch::scene::ISceneNode *cam = g_device->sceneManager->activeCamera;
    if (cam)
    {
        glitch::core::vector3df camPos = cam->getAbsolutePosition();
        glitch::core::vector3df flarePos = m_lensFlareSceneNode->getAbsolutePosition();

        int sx = 0;
        int sy = 0;
        if (CLevel::m_instance->GetScreenCoordinatesFrom3DPosition(flarePos, sx, sy))
        {
            int distX = g_ScreenW - sx;
            int minX = (sx <= distX) ? sx : distX;
            int distY = g_ScreenH - sy;
            int minY = (sy <= distY) ? sy : distY;
            int minEdge = (minY < minX) ? minY : minX;
            if (minEdge > 0)
            {
                glitch::core::vector3df hitPos = zeroVec3();
                glitch::core::triangle3df hitTri = zeroTri3();
                ECollisionTypes colType;
                if (!CollisionCheck(camPos, m_zonesManager->m_unk_0, flarePos, hitPos, hitTri, colType, true))
                {
                    int alpha = (minEdge * 255) / 60;
                    targetAlpha = (alpha > 255) ? 255 : alpha;
                }
            }
        }
    }

    int curAlpha = m_unk_1E0;
    if (curAlpha < targetAlpha)
    {
        int next = curAlpha + (dtMs * 255) / 300;
        m_unk_1E0 = (next > targetAlpha) ? targetAlpha : next;
        curAlpha = m_unk_1E0;
    }
    else if (curAlpha > targetAlpha)
    {
        int next = curAlpha - (dtMs * 255) / 300;
        m_unk_1E0 = (next < targetAlpha) ? targetAlpha : next;
        curAlpha = m_unk_1E0;
    }

    m_lensFlareSceneNode->SetAlpha(static_cast<unsigned char>(curAlpha));
}

bool CLevel::VisibilityCheck(glitch::core::vector3df start, CZone *startZone,
                             glitch::core::vector3df end, CZone *endZone,
                             bool flag1, bool flag2)
{
    if (!startZone || !endZone ||
        startZone->m_unk_F8.size() != 0 ||
        endZone->m_unk_F8.size() != 0)
    {
        glitch::core::vector3df hitPos = zeroVec3();
        glitch::core::triangle3df hitTri = zeroTri3();
        ECollisionTypes colType;
        return !m_collisionManager->CollideRayWithWorld(start, end, hitPos, hitTri, colType, flag1, flag2);
    }

    std::vector<CZone *> zones;
    std::vector<glitch::core::vector3df> points;
    CZone *reachedZone = startZone->CheckChangedZone(start, end, zones, points, 0);
    if (reachedZone != endZone)
        return false;

    glitch::core::vector3df hitPos = zeroVec3();
    glitch::core::triangle3df hitTri = zeroTri3();
    ECollisionTypes colType;
    return !m_collisionManager->CollideRayWithZones(start, end, hitPos, hitTri, colType, flag1, zones, points, flag2);
}

void CLevel::EndCinematic(bool showControls)
{
    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->OnStopCinematic();

    m_playerComponent->EndCinematic();
    if (showControls)
        CLevel::m_instance->ShowAllControls(true);

    CLevel::m_instance->m_unk_52 = false;
    CLevel::m_instance->m_unk_94 = 0.0f;
    CLevel::m_instance->m_unk_98 = g_00514750->m_54;

    if (CLevel::m_instance->m_weaponManager->CurrentWeaponIsSniper())
        getHud()->EnableSniperMode(true);
    else
        getHud()->ShowCrosshair(true);

    FlashManager::GetInstance()->SetButtonVisible(10, false);

    if (CLuaScriptManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "../../src/Gameplay/Core/Scripts/LuaScript.h");
    CLuaScriptManager::Singleton->EndCinematic();

    getHud()->HideTextHint();
    CLevel::m_instance->m_pickupManager.SetBillboardsVisible(true);
    m_unk_18C = false;
}

void CLevel::StartCinematic(const glitch::core::vector3df &target, float duration, bool skippable)
{
    m_unk_18C = skippable;
    m_unk_398 = Application::GetInstance()->m_unk_70;

    if (m_unk_71)
        getHud()->SniperZoomOut();

    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->OnStartCinematic();

    m_playerComponent->StartCinematic(target, duration);
    CLevel::m_instance->ShowAllControls(false);
    CLevel::m_instance->m_unk_52 = false;
    CLevel::m_instance->m_unk_94 = 1.0f;
    CLevel::m_instance->m_unk_98 = g_00514750->m_54;

    getHud()->ShowCrosshair(false);

    if (skippable)
    {
        float scale = FlashManager::GetInstance()->m_unk_B8;
        float barH = g_00514750->m_4c;
        int btnX = 0;
        int btnY = 0;
        FlashManager::GetInstance()->GetPosition("btn_skip", btnX, btnY);
        glitch::core::recti bounds = {0, 0, 0, 0};
        FlashManager::GetInstance()->GetBounds(bounds, "btn_skip");
        int btnH = bounds.m_unk_C - bounds.m_unk_4;
        FlashManager::GetInstance()->SetPosition(
            "btn_skip", btnX,
            ((g_ScreenH - static_cast<int>(barH)) - (btnH >> 1)) - static_cast<int>(5.0f / scale));

        int lang = Application::GetInstance()->m_unk_88;
        float textOffset;
        if (lang == 6 || lang == 1 || lang == 4 || lang == 8)
            textOffset = -30.0f;
        else if (lang == 5 || lang == 9)
            textOffset = -11.0f;
        else
            textOffset = -14.5f;

        FlashManager::GetInstance()->GetPosition("btn_skip", btnX, btnY);
        int txtX = 0;
        int txtY = 0;
        FlashManager::GetInstance()->GetPosition("txt_skip", txtX, txtY);
        FlashManager::GetInstance()->SetPosition("txt_skip", txtX, static_cast<int>(textOffset / scale));
        FlashManager::GetInstance()->SetButtonVisible(10, true);
        FlashManager::GetInstance()->SetVisible("txt_skip", true, false);
    }

    if (CLuaScriptManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "../../src/Gameplay/Core/Scripts/LuaScript.h");
    CLuaScriptManager::Singleton->StartCinematic();

    getHud()->HideTextHint();
    m_pickupManager.SetBillboardsVisible(false);
    m_weaponManager->StopShooting(false);

    if (m_player && m_player->GetComponent(0x1d))
        static_cast<CPlayerBaseComponent *>(m_player->GetComponent(0x1d))->ClearHurtEffects();

    if (CZonesManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");

    std::vector<CZone *> &zones = CZonesManager::Singleton->m_unk_24;
    for (unsigned int i = 0; i < zones.size(); ++i)
    {
        CZone *zone = zones[i];
        if (zone->m_unk_8C > 0)
        {
            for (unsigned int j = 0; j < zone->m_unk_54.size(); ++j)
            {
                CSoldierAIComponent *ai = static_cast<CSoldierAIComponent *>(zone->m_unk_54[j]->GetComponent(0x2d));
                if (ai)
                    ai->StopShootSound();
            }
        }
    }
}

void CLevel::RestartLevel(bool fromCheckpoint)
{
    if (!fromCheckpoint)
    {
        Application::GetInstance()->DeleteSaveGame();
        if (CGameProgress::Singleton[0] == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
        CGameProgress::Singleton[0]->m_unk_4 = 0;
        if (CGameProgress::Singleton[0] == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
        CGameProgress::Singleton[0]->Save();
        m_unk_5C = -1;
    }

    m_unk_12C[0] = 0;
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    SetZoneGroup(CGameProgress::Singleton[0]->m_unk_4, true, false);

    GS_IngameLoading *loading = new GS_IngameLoading(true);
    loading->m_unk_14 = fromCheckpoint ? m_unk_84 : m_unk_88;
    Application::GetInstance()->m_gxStateStack.PushState(loading);

    if (getHud()->IsCrouching())
        getHud()->ToggleCrouching();
}
