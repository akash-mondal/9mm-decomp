// The copy of FingerSlideTrace::~FingerSlideTrace(), which the compiler makes by itself, is in this file.
#include "game/CLevel.h"
#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CAIController.h"
#include "game/CArmorManager.h"
#include "game/CBulletTime.h"
#include "game/CCameraShaker.h"
#include "game/CCollisionManager.h"
#include "game/CComponentLevelProperties.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLightComponent.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CPlayerBaseComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CSpawnPointObject.h"
#include "game/CStrings.h"
#include "game/CTargetableComponent.h"
#include "game/CTrophyManager.h"
#include "game/CUpgradesManager.h"
#include "game/CWayPointObject.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/DroppableItemsManager.h"
#include "game/EnemySoundsManager.h"
#include "game/EventManager.h"
#include "game/FingerSlideTrace.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/GS_InGameMenuFlash.h"
#include "game/GS_IngameLoading.h"
#include "game/GS_Loading.h"
#include "game/GS_MainMenuLoading.h"
#include "game/GS_MissionFailed.h"
#include "game/IComponent.h"
#include "game/LensFlareSceneNode.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/PickupManager.h"
#include "game/PlayerComponent.h"
#include "game/PostEffects.h"
#include "game/QuickTapMinigame.h"
#include "game/SReloadTask.h"
#include "game/TTarget.h"
#include "game/VoxSoundManager.h"
#include "glitch/IDevice.h"
#include "glitch/core/SAllocator.h"
#include "glitch/core/math.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/io/IReadFile.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/video/detail/globalmaterialparametermanager.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "game/GlobalEventManager.h"
#include "game/CGameObjectManager.h"
#include "game/RemotePlayerComponent.h"
#include "game/MpProfile.h"
#include "game/XPlayerManager.h"
#include "game/COnline.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/CZonePortal.h"
#include "game/C9mmSceneManager.h"
#include "glitch/core/line3d.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/CMaterial.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#define SAFE_DELETE(pointer) if (pointer) { delete pointer; pointer = NULL; }

typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CGlobalMaterialParameterManager,
    glitch::video::detail::globalmaterialparametermanager::SEmptyBase> CGlobalMaterialParameters;

namespace Menus {

void MakeSingleplayerSummary();

}
extern glitch::IDevice *g_device;
extern C9mmSceneManager *g_sceneManager;
extern int g_ScreenW;
extern int g_ScreenH;
extern "C" void EnableGyroscope(bool enable);
void GXCharToChar(char *destination, const char *source, bool flag);
void GetStringForKeycode(char *text, int keycode);
int S_GetTime();
int random(int minimum, int maximum);

struct LevelInfo {
    const char *m_fileName;
    int m_unk_4;
    int m_unk_8;
    int m_objectiveId;
};

LevelInfo *GetLevelInfoSP(int level);
float GetDeviceScaleFactor();
bool IsHighGraphicsDevice();
void IGPSendGameInfo(bool start);
void ScaleRimlightIntensity(glitch::scene::ISceneNode *node, float scale);

enum {
    MP_MAX_PLAYERS = 12,
    LAST_SP_LEVEL = 11,
    FIRST_REPLICATED_OBJECT = -31234,
    LAST_REPLICATED_OBJECT = -1234,
    REPLICATED_OBJECT_LIFETIME = 60000
};

static const float MIN_ENEMY_SPAWN_DISTANCE[4] = { 2500.0f, 1500.0f, 700.0f, 300.0f };

CLevel *CLevel::m_instance = NULL;
bool CLevel::m_bNoSaveToDisk = false;

static inline float GetVolumeRatio(float value, float range)
{
    float ratio = 0.5f;
    if (range != 0.0f)
        ratio = 0.0f + value / range;
    return ratio;
}

const std::deque<ReplicatedObject> &CLevel::GetReplicatedObjects() const
{
    return m_replicatedObjects;
}

void CLevel::OpenIngameMenu()
{
    m_playerComponent->ForceReleaseButtons();
    m_fingerSlideTrace.Reset();

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        MpManager::GetInstance()->MP_StopMusic();
        if (m_playerComponent->m_unk_180 == 4) {
            m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 170.0f);
            FlashManager::GetInstance()->SetButtonVisible(13, true);
            FlashManager::GetInstance()->SetButtonVisible(15, true);
        }
    }

    std::string menuName = FlashManager::GetInstance()->GetCurrentMenuName();
    if (menuName != "IgmSummaryScreen" && menuName != "ConfrimForActionMenuState") {
        GS_InGameMenuFlash *menu = new GS_InGameMenuFlash();
        Application::GetInstance()->m_gxStateStack.PushState(menu);
        Application::GetInstance()->m_unk_99 = false;
    }
}

void CLevel::Init()
{
    if (m_memoryStream) {
        delete m_memoryStream;
        m_memoryStream = NULL;
    }

    m_pickupManager.Init();
    m_unk_250 = 0;
    m_unk_254 = 15;
    m_unk_1F4 = false;
    m_unk_5C = -1;
    m_unk_394 = 0;
    m_unk_16A = true;
    m_unk_19C = false;
    m_unk_148 = 0;

    if (!GetLevel()->m_unk_70) {
        m_weaponManager->OnLevelStart();
        if (!MpManager::GetInstance()->IsMultiplayerGame())
            CGameProgress::GetInstance()->AddLevelWeapons();
    }

    CreatePlayers(12);
    g_sceneManager->update(-123456.0f, false);
    CAIController::GetInstance()->Reset();
    CZonesManager::GetInstance()->Init();
    CLuaScriptManager::GetInstance()->Init();

    for (int i = 0; i < GetNoPlayers(); ++i) {
        GetPlayerWithIndex(i)->Init(NULL);
        MpManager *multiplayer = MpManager::GetInstance();
        if (!multiplayer->m_unk_4510.empty() && !multiplayer->MP_IsPlayerAssigned(i))
            MpManager::GetInstance()->m_unk_4510[i]->m_gameObject->Enable(false);
    }

    if (m_componentLevelProperties && m_componentLevelProperties->m_unk_68)
        s_bDebugCol = true;

    if (!MpManager::GetInstance()->IsMultiplayerGame() && !GetLevel()->m_unk_70)
        Application::GetInstance()->Load();

    if (!GetLevel()->m_unk_70 && !MpManager::GetInstance()->IsMultiplayerGame())
        m_unk_234.Init(Application::GetInstance()->GetLevelIndexSP(m_unk_6C.c_str()));

    if (!GetLevel()->m_unk_70) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideTextHint();
        IGPSendGameInfo(true);
        CGameCamera::s_animObject = NULL;
    } else {
        GlobalEventManager::GetInstance()->attach(6, m_gameCamera);
        GlobalEventManager::GetInstance()->attach(5, m_gameCamera);
    }

    CCameraShaker::GetInstance()->Reset();
}

void CLevel::Update()
{
    GetLevel()->StartPostEffect(10);
    GetLevel()->SetEffectBrightnessParams(CGameSettings::GetInstance()->m_unk_70);

    int realDeltaTime;
    float realTime = static_cast<float>(Application::GetInstance()->m_unk_74);
    m_unk_30 += realTime;
    CBulletTime::GetInstance()->Update(realTime);
    const float time = static_cast<float>(CBulletTime::GetInstance()->GetTimeDelta());
    const int deltaTime = static_cast<int>(time);
    CLuaScriptManager::GetInstance()->Update(deltaTime);

    while (m_unk_394 > 0) {
        CSpawnPointObject *spawnPoint = GetLevel()->FindSpawnPointInRooms(m_unk_394);
        m_unk_394 = 0;
        if (spawnPoint)
            spawnPoint->SpawnedHere();
    }

    if (m_unk_52 && m_unk_54 > 0)
        m_unk_54 -= realTime;
    if (m_unk_A0 > 0)
        m_unk_A0 -= realTime;

    realDeltaTime = static_cast<int>(realTime);
    CAIController::GetInstance()->Update(realDeltaTime);
    CZonesManager::GetInstance()->Update(time);
    ILevelPool::Update(deltaTime);

    if (!m_unk_70) {
        m_collisionManager->ForceCheckZone(m_player->m_unk_CC);
        m_player->Update(deltaTime);
        m_collisionManager->ForceCheckZone(NULL);
    }
    m_gameCamera->Update(deltaTime);
    if (!m_unk_70)
        m_weaponManager->Update(deltaTime);
    UpdateLensFlare(deltaTime);
    m_pickupManager.Update(deltaTime);
    if (!m_unk_70)
        QuickTapMinigame::GetInstance()->Update(deltaTime);
    CCameraShaker::GetInstance()->UpdateCamera(deltaTime);
    if (!m_unk_70) {
        EnemySoundsManager::GetInstance()->Update(deltaTime);
        VoxSoundManager::GetInstance()->Update(deltaTime);
    }
    m_fingerSlideTrace.Update(deltaTime);
    UpdateCinematcTimer(realDeltaTime);

    if (m_unk_120 > 0) {
        m_unk_120 -= realTime;
        if (m_unk_120 <= 0) {
            m_unk_120 = 0;
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideDialog();
        }
    }
    if (m_unk_124 > 0) {
        m_unk_124 -= realTime;
        if (m_unk_124 <= 0) {
            m_unk_124 = 0;
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideTextHint();
        }
    }
    if (m_unk_128 > 0) {
        m_unk_128 -= realTime;
        if (m_unk_128 <= 0)
            m_unk_128 = 0;
    }

    if (IsHighGraphicsDevice()) {
        const float moveY = m_playerComponent->CPlayerControl::m_unk_10;
        const float moveX = m_playerComponent->CPlayerControl::m_unk_C;
        float blur = (sqrtf(moveX * moveX + moveY * moveY) - 1.0f) * 0.2f;
        float sprintBlur = 0.0f;
        const float maximumBlur = 1.0f;
        if (m_playerComponent->IsSprinting())
            sprintBlur = (1.0f - m_gameCamera->m_unk_264) * 1.5f;
        blur = std::min(maximumBlur, std::max(blur, sprintBlur));

        if (blur > 0.0f) {
            if (m_unk_17C == -1)
                StartPostEffect(4);
        } else {
            StopPostEffect(false, 4);
        }
        if (m_unk_17C == 4) {
            const float amount = blur * -0.5f + 0.5f;
            static_cast<PostEffects::EffectParamRadialBlur *>(m_postEffects->m_unk_C[8])->m_unk_10 = amount * amount;
        }
    }

    UpdatePostEffect(deltaTime);
    UpdateFadeAlpha(deltaTime);
    UpdateAmbientSounds(realDeltaTime);
    m_collisionManager->Debug();

    if (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsServer())
        UpdateReplicatedObjects();
}

bool CLevel::GetTargetHitByRay(TTarget &target, TTarget &friendTarget, const Capsule &ray, const CGameObject *ignored, bool, int team)
{
    target.Reset();
    friendTarget.Reset();

    CZonesManager *zones = CZonesManager::GetInstance();
    for (std::vector<CZone *>::iterator zone = zones->m_unk_24.begin(); zone != zones->m_unk_24.end(); ++zone) {
        if ((*zone)->m_unk_8C <= 0)
            continue;
        std::vector<CGameObject *> &objects = (*zone)->m_unk_54;
        for (std::vector<CGameObject *>::iterator it = objects.begin(); it != objects.end(); ++it) {
            CGameObject *object = *it;
            if (object == ignored)
                continue;
            if (object->m_destroyableComponent && !object->m_targetableComponent->IsNonHumanEnemy())
                continue;
            if (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsTeamGame()) {
                MpPlayer *player = MpManager::GetInstance()->GetMpPlayer(object);
                if (player && player->m_unk_18 == team) {
                    object->CheckCollisionWithRay(ray, friendTarget, false);
                    continue;
                }
            }
            if (object->IsTargetable() && object->IsTargetVisible() && object->IsVisible() && !object->IsDead())
                object->CheckCollisionWithRay(ray, target, false);
        }
    }
    return target.m_unk_0 != NULL;
}

void CLevel::StartNextLevel()
{
    const int level = Application::GetInstance()->GetLevelIndexSP(m_unk_6C.c_str());

    MpManager *multiplayer = MpManager::GetInstance();
    if ((multiplayer && multiplayer->IsMultiplayerGame()) || level == -1)
    {
        QuitToMainMenu(false);
        return;
    }

    Application::GetInstance()->DeleteSaveGame();

    const int nextLevel = level + 1;
    if (level >= 0 && nextLevel <= LAST_SP_LEVEL)
    {
        GS_Loading *loading = new GS_Loading();
        loading->m_unk_18 = GetLevelInfoSP(nextLevel)->m_fileName;

        CGameProgress::GetInstance()->m_unk_8[level + 1] = true;
        CGameProgress::GetInstance()->m_unk_0 = nextLevel;
        CGameProgress::GetInstance()->m_unk_4 = 0;
        CGameProgress::GetInstance()->Save();
        CGameProgress::GetInstance()->m_trophyManager.OnSpLevelStart();
        CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->ActivateArmor(1);

        FlashManager::GetInstance()->PopAll();
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(loading);
        Application::GetInstance()->m_gxStateStack.ResetTouch();
    }
    else
    {
        CGameProgress::GetInstance()->m_unk_4 = 0;
        CGameProgress::GetInstance()->Save();
        GS_FlashMainMenu::s_showCredits = true;
        QuitToMainMenu(true);
    }
}

void CLevel::CreatePlayers(int noPlayers)
{
    if (!(noPlayers >= 0 && noPlayers <= MP_MAX_PLAYERS))
        printf("assert %s failed(%d) %s\n", "noPlayers >= 0 && noPlayers <= MP_MAX_PLAYERS", 1484, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Level/Level.cpp");
    CZone *room = CZonesManager::GetInstance()->m_unk_24[0];
    if (!room)
        printf("assert %s failed(%d) %s\n", "room && \"No Room Found to Spawn The Players \"", 1488, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Level/Level.cpp");

    m_unk_E0[0] = 10;
    m_unk_E0[1] = 14;
    m_unk_E0[2] = 0;
    m_unk_E0[3] = 11;
    m_unk_E0[4] = 1;
    m_unk_E0[5] = 12;
    m_unk_E0[6] = 2;
    m_unk_E0[7] = 9;
    m_unk_E0[8] = 0;
    m_unk_E0[9] = 9;
    m_unk_E0[10] = 1;
    m_unk_E0[11] = 9;

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        if (MpManager::GetInstance()->IsServer()) {
            MpManager::GetInstance()->InitPostEffect();
            MpManager::GetInstance()->m_unk_4 = 0;
        }

        for (int i = 0; i < noPlayers; ++i) {
            static const int _teamIndex[] = { 1, 2, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1 };
            const char *models[] = {
                "MC.bdae", "el_diablo.bdae", "mex_gang_05.bdae", "barkley.bdae",
                "mex_gang_04.bdae", "piscotta.bdae", "mex_gang_02.bdae", "swat_03.bdae",
                "mex_gang_05.bdae", "swat_03.bdae", "mex_gang_04.bdae", "swat_03.bdae"
            };
            MpPlayer *player = NULL;
            const int localIndex = MpManager::GetInstance()->m_unk_4;
            if (localIndex == i) {
                player = new MpPlayer(i, 0);
                if (MpManager::GetInstance()->IsServer()) {
                    int team = 0;
                    if (MpManager::GetInstance()->IsTeamGame())
                        team = _teamIndex[localIndex];
                    char *name = MpManager::GetInstance()->IsLocal() ? MpProfile::GetInstance()->pad_0 : XPlayerManager::GetInstance()->pad_12;
                    MpManager::GetInstance()->MP_AddPlayerDetails(name, 0, 0, team, -1);
                    player->m_unk_18 = team;
                    int experience;
                    if (MpManager::GetInstance()->IsLocal())
                        experience = MpProfile::GetInstance()->m_unk_20;
                    else
                        experience = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
                    player->m_unk_34 = experience;
                }
                m_player = m_gameObjectManager->CreateObjectFromLibrary(1004, NULL, models[i]);
                m_playerComponent = static_cast<PlayerComponent *>(m_player->GetComponent(0x21));
                const int spawnPoint = GetRandomSpawnPoint(player->m_unk_18, true);
                m_playerComponent->m_unk_1D0 = spawnPoint;
                m_playerComponent->m_unk_170 = i;
                m_playerComponent->m_unk_480 = i;
                ScaleRimlightIntensity(m_player->GetSceneNode(), 0.2f);
                player->m_gameObject = m_player;
                MpManager::GetInstance()->m_unk_4510.push_back(player);

                m_gameCamera = m_gameObjectManager->CreateObject(13535, NULL, NULL);
                m_gameCamera->Init();
                m_gameCamera->Update(0);
                m_gameCamera->setTarget(m_player, 0.0f, m_player->GetHeight(), glitch::core::vector3df(0.0f, 0.0f, 1.0f));
                m_playerComponent->m_gameCamera = m_gameCamera;
            } else {
                player = new MpPlayer(i, 0);
                player->m_gameObject = m_gameObjectManager->CreateObjectFromLibrary(1002, NULL, models[i]);
                RemotePlayerComponent *component = static_cast<RemotePlayerComponent *>(player->GetRemotePlayerComponent());
                component->m_unk_14 = i;
                component->m_unk_30 = GetRandomSpawnPoint(player->m_unk_18, true);
                component->m_unk_7C = i;
                ScaleRimlightIntensity(player->m_gameObject->GetSceneNode(), 0.2f);
                if (MpManager::GetInstance()->IsServer()) {
                    int team = 0;
                    if (MpManager::GetInstance()->IsTeamGame())
                        team = _teamIndex[i];
                    MpManager::GetInstance()->MP_AddPlayerDetails(NULL, -1, i, team, -1);
                }
                player->m_gameObject->Enable(false);
                MpManager::GetInstance()->m_unk_4510.push_back(player);
            }
        }
    } else {
        m_unk_5A = false;
        m_unk_5B = m_unk_6C == "final_battle.lvc";
        const bool isJungle = m_unk_6C == "mexico_jungle.lvc";
        const bool isFirstMission = m_unk_6C == "nc_mission_01.lvc";
        PlayerComponent *component;
        int character;
        if (!isJungle) {
            m_player = m_gameObjectManager->CreateObjectFromLibrary(isFirstMission ? 404 : 13580, NULL, NULL);
            m_playerComponent = static_cast<PlayerComponent *>(m_player->GetComponent(0x21));
            component = static_cast<PlayerComponent *>(m_player->GetComponent(0x21));
            component->m_unk_1D0 = m_unk_88;
            character = 0;
        } else {
            m_player = m_gameObjectManager->CreateObjectFromLibrary(403, NULL, NULL);
            m_playerComponent = static_cast<PlayerComponent *>(m_player->GetComponent(0x21));
            component = static_cast<PlayerComponent *>(m_player->GetComponent(0x21));
            component->m_unk_1D0 = m_unk_88;
            character = 2;
        }
        component->m_unk_480 = character;
        m_gameCamera = m_gameObjectManager->CreateObject(13535, NULL, NULL);
        m_gameCamera->Init();
        m_gameCamera->Update(0);
        m_gameCamera->setTarget(m_player, 0.0f, m_player->GetHeight(), glitch::core::vector3df(0.0f, 0.0f, 1.0f));
        component->m_gameCamera = m_gameCamera;
    }
    m_weaponManager->SetPlayerObject(m_player);
}

CLevel::~CLevel()
{
    m_weaponManager->RestoreLoadedAmmoFromAllWeapons();
    SAFE_DELETE(m_weaponManager);
    SAFE_DELETE(m_postEffects);

    if (!m_unk_70) {
        MpManager::GetInstance()->MP_EndCommunication();
    } else {
        GlobalEventManager::GetInstance()->detach(6, m_gameCamera);
        GlobalEventManager::GetInstance()->detach(5, m_gameCamera);
    }

    SAFE_DELETE(m_memoryStream);
    g_sceneManager->clear();

    for (int i = 0; i < MpManager::GetInstance()->m_unk_4510.size(); ++i) {
        MpPlayer *player = MpManager::GetInstance()->m_unk_4510[i];
        if (player) {
            CGameObject *object = player->m_gameObject;
            if (object && object->m_unk_CC)
                object->m_unk_CC->RemoveObject(object);
            if (m_player == object) {
                m_player = NULL;
                m_playerComponent = NULL;
            }
            SAFE_DELETE(MpManager::GetInstance()->m_unk_4510[i]);
        }
    }
    MpManager::GetInstance()->m_unk_4510.clear();

    SAFE_DELETE(m_player);
    SAFE_DELETE(m_gameCamera);
    SAFE_DELETE(m_componentLevelProperties);
    m_unk_140 = 0;
    delete CLuaScriptManager::Singleton;
    m_unk_1E8.clear();
    SAFE_DELETE(m_zonesManager);
    SAFE_DELETE(m_collisionManager);
    m_instance = NULL;
    GlobalEventManager::GetInstance()->ClearEventsFromQueue();
    Application::GetInstance()->UnloadLevelStrings();
    delete CAIController::Singleton;
    Destroy();
    SAFE_DELETE(m_gameObjectManager);
    g_sceneManager->setActiveCamera(NULL);

    {
        glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
        boost::intrusive_ptr<glitch::video::CMaterial> material = driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(0), true);
        driver->setMaterial(material, NULL);
        driver->m_unk_B4->removeUnused();
        driver->m_textureManager->removeUnused();
    }

    delete CBulletTime::Singleton;
    UnloadPVS();
}

int CLevel::GetRandomSpawnPoint(int team, bool ignoreDistance)
{
    std::vector<int> candidates;
    int attempt = 0;
    if (ignoreDistance)
    {
        if (!CZonesManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        CZonesManager *manager = CZonesManager::Singleton;
        for (std::vector<CZone *>::iterator i = manager->m_unk_24.begin(); i != manager->m_unk_24.end(); ++i)
        {
            CZone *zone = *i;
            for (std::vector<CSpawnPointObject *>::iterator j = zone->m_unk_80.begin();
                 j != zone->m_unk_80.end(); ++j)
            {
                if (team == 0 || ((team == 1) == (*j)->IsForCops()))
                {
                    int spawnId = (*j)->m_unk_54;
                    candidates.push_back(spawnId);
                }
            }
        }
    }
    else
    {
        while (candidates.empty() && attempt < 4)
        {
            GetSpawnPointAtADistance(team, static_cast<int>(MIN_ENEMY_SPAWN_DISTANCE[attempt]), 300, candidates);
            ++attempt;
        }
    }

    int idx = random(0, static_cast<int>(candidates.size()) - 1);
    return candidates.at(static_cast<unsigned long>(idx));
}

void CLevel::GetSpawnPointAtADistance(int team, int minEnemyDistance, int minFriendDistance, std::vector<int> &spawnPoints)
{
    CZonesManager *zones = CZonesManager::GetInstance();
    for (std::vector<CZone *>::iterator it = zones->m_unk_24.begin(); it != zones->m_unk_24.end(); ++it) {
        CZone *zone = *it;
        for (std::vector<CSpawnPointObject *>::iterator spawnPoint = zone->m_unk_80.begin(); spawnPoint != zone->m_unk_80.end(); ++spawnPoint) {
            float enemyDistance;
            float friendDistance;
            MpManager::GetInstance()->MP_GetClosestEnemyAndFriendDistTo(team, (*spawnPoint)->m_unk_58, friendDistance, enemyDistance);
            if (minEnemyDistance > enemyDistance || minFriendDistance > friendDistance)
                continue;
            const int id = (*spawnPoint)->m_unk_54;
            spawnPoints.push_back(id);
        }
    }
}

void CLevel::ShowMessage(const char *msgName, int duration, glitch::core::vector3df pos, bool is3D)
{
    Application *app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_4C;

    int strId = Application::GetInstance()->m_unk_44->GetStringIdFromName(msgName);
    if (strId >= 0)
    {
        CStrings *strings = Application::GetInstance()->m_unk_44;
        const char *voiceName = reinterpret_cast<const char *>(strings->m_unk_8) +
                                reinterpret_cast<const int *>(strings->m_unk_C)[strId];
        if (voiceName && voiceName[0] != '\0' && voiceName[0] != '-')
        {
            if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play(voiceName, pos, 0, is3D);
            m_unk_38 = voiceName;
        }

        strings = Application::GetInstance()->m_unk_44;
        const char *rawText = reinterpret_cast<const char *>(strings->m_unk_0) +
                              reinterpret_cast<const int *>(strings->m_unk_4)[strId];
        char buf[1024];
        GXCharToChar(buf, rawText, false);

        FormatMessage(strId, buf);
        m_unk_120 = duration;
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowDialog(buf);
    }

    app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_48;
}

void CLevel::ShowMessageEx(const char *msgName, int duration, bool flag1, bool persist)
{
    Application *app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_4C;

    int strId = Application::GetInstance()->m_unk_44->GetStringIdFromName(msgName);
    if (persist)
        m_unk_5C = strId;

    if (strId < 0)
    {
        m_unk_5C = -1;
        app = Application::GetInstance();
        app->m_unk_44 = app->m_unk_48;
        return;
    }

    CStrings *strings = Application::GetInstance()->m_unk_44;
    const char *voiceName = reinterpret_cast<const char *>(strings->m_unk_8) +
                            reinterpret_cast<const int *>(strings->m_unk_C)[strId];
    if (voiceName && voiceName[0] != '\0' && voiceName[0] != '-')
    {
        glitch::core::vector3df zero = {0.0f, 0.0f, 0.0f};
        if (VoxSoundManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play(voiceName, zero, 0, false);
    }

    int isSpecialLang = (Application::GetInstance()->m_unk_88 == 1);
    strings = Application::GetInstance()->m_unk_44;
    const char *rawText = reinterpret_cast<const char *>(strings->m_unk_0) +
                          reinterpret_cast<const int *>(strings->m_unk_4)[strId];
    char buf[1024];
    GXCharToChar(buf, rawText, isSpecialLang);

    app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_48;

    FormatMessage(strId, buf);
    m_unk_124 = duration;
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowTextHint(buf, flag1, persist);
}

int CLevel::FormatMessage(int messageId, char *message)
{
    if (!CGameProgress::Singleton[0])
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                    "../../src/GameProgress.h");
    if (CGameProgress::Singleton[0]->m_unk_0 != 0)
        return 0;
    if (!MpManager::Singleton)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                    "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->IsMultiplayerGame())
        return 0;

    char format[1024];
    char otherKey[128];
    char key[128];
    std::strcpy(format, message);
    for (unsigned int index = 0; index < std::strlen(format); ++index) {
        if (format[index] == '%' && index < std::strlen(format) - 1 && format[index + 1] == 'S')
            format[index + 1] = 's';
    }
    if (messageId == 0x4f || messageId == 0x1d || messageId == 0x1e || messageId == 0x1f || messageId == 0x18) {
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_518);
        glitch::core::stringc movementKeys(key);
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_520);
        movementKeys.append(",");
        movementKeys.append(key);
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_51C);
        movementKeys.append(",");
        movementKeys.append(key);
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_524);
        movementKeys.append(",");
        movementKeys.append(key);
        std::sprintf(message, format, movementKeys.c_str());
        return 0;
    }
    if (messageId == 0x51 || messageId == 0x22)
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_504);
    else if (messageId == 0x52)
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_4FC);
    else if (messageId == 0x53)
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_4F0);
    else if (messageId == 0x54) {
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_4F4);
        GetStringForKeycode(otherKey, CGameSettings::GetInstance()->m_unk_510);
        glitch::core::stringc weaponKeys(otherKey);
        GetStringForKeycode(otherKey, CGameSettings::GetInstance()->m_unk_514);
        weaponKeys.append(",");
        weaponKeys.append(otherKey);
        std::sprintf(message, format, key, weaponKeys.c_str());
        return 0;
    }
    else if (messageId == 0x55 || messageId == 0x4c || messageId == 0x21) {
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_4FC);
        GetStringForKeycode(otherKey, CGameSettings::GetInstance()->m_unk_518);
        glitch::core::stringc movementKeys(otherKey);
        GetStringForKeycode(otherKey, CGameSettings::GetInstance()->m_unk_520);
        movementKeys.append(",");
        movementKeys.append(otherKey);
        GetStringForKeycode(otherKey, CGameSettings::GetInstance()->m_unk_51C);
        movementKeys.append(",");
        movementKeys.append(otherKey);
        GetStringForKeycode(otherKey, CGameSettings::GetInstance()->m_unk_524);
        movementKeys.append(",");
        movementKeys.append(otherKey);
        if (messageId == 0x21)
            std::sprintf(message, format, key, movementKeys.c_str());
        else
            std::sprintf(message, format, movementKeys.c_str(), key);
        return 0;
    }
    else if (messageId == 0x56)
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_508);
    else if (messageId == 0x57)
        GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_50C);
    else
        return 0;
    std::sprintf(message, format, key);
    return 0;
}

void CLevel::UpdateReplicatedObjects()
{
    if (!MpManager::GetInstance()->IsServer())
        return;

    const int time = S_GetTime();
    while (!m_replicatedObjects.empty()) {
        const ReplicatedObject &object = m_replicatedObjects.back();
        if (time - object.m_unk_4 <= REPLICATED_OBJECT_LIFETIME)
            break;
        if (!MpManager::GetInstance()->MP_AddPickUpItemMessage(-1, object.m_replicatedObject))
            m_replicatedObjects.pop_back();
    }
}

CGameObject *CLevel::GetPlayerWithIndex(int index)
{
    if (MpManager::GetInstance()->IsMultiplayerGame())
        return MpManager::GetInstance()->m_unk_4510[index]->m_gameObject;
    return m_player;
}

int CLevel::GetNoPlayers()
{
    if (MpManager::GetInstance()->IsMultiplayerGame())
        return MpManager::GetInstance()->m_unk_4510.size();
    return 1;
}

void CLevel::UpdateAmbientSounds(int)
{
    const bool isPaused = m_instance && m_instance->m_unk_70;
    if (isPaused)
        return;
    const bool isLoaded = m_zonesManager && m_zonesManager->m_unk_0 && m_player;
    if (!isLoaded || CGameSettings::GetInstance()->m_unk_F || CGameSettings::GetInstance()->m_unk_10)
        return;

    CZone *zone = m_zonesManager->m_unk_0;
    std::vector<CZonePortal *> portals(zone->m_unk_98);
    float totalVolume = 0.0f;
    std::vector<std::pair<std::string, float> > sounds;

    for (int i = 0; i != portals.size(); ++i) {
        CZone *otherZone = portals[i]->m_unk_4C;
        if (zone == otherZone)
            otherZone = portals[i]->m_unk_50;
        const glitch::core::vector3df closest = glitch::core::line3df(portals[i]->m_vertices[2], portals[i]->m_vertices[3]).getClosestPoint(m_player->m_unk_58);
        const int distance = static_cast<int>((m_player->m_unk_58 - closest).getLength());
        if (distance < portals[i]->GetAmbianceCrossfadeDistance()) {
            if (otherZone) {
                const float volume = GetVolumeRatio(static_cast<float>(portals[i]->GetAmbianceCrossfadeDistance() - distance), (static_cast<float>(portals[i]->GetAmbianceCrossfadeDistance())));
                totalVolume += volume;
                sounds.push_back(std::make_pair(otherZone->m_unk_110.c_str(), volume));
            }
        } else {
            VoxSoundManager::GetInstance()->SetVolumeByHandleId(otherZone->m_unk_110.c_str(), -1, 0.0f);
        }
    }

    sounds.push_back(std::make_pair(zone->m_unk_110.c_str(), 1.0f));
    totalVolume += 1.0f;

    for (int i = 0; i != sounds.size(); ++i) {
        const float volume = GetVolumeRatio(sounds[i].second, totalVolume);
        if (!VoxSoundManager::GetInstance()->IsPlaying(sounds[i].first.c_str()))
            VoxSoundManager::GetInstance()->Play(sounds[i].first.c_str(), glitch::core::vector3df(), 0, false);
        VoxSoundManager::GetInstance()->SetVolumeByHandleId(sounds[i].first.c_str(), -1, volume);
    }
}

CLevel::CLevel(bool isMenuLevel)
    : m_unk_30(0)
    , m_isRestarting(true)
    , m_unk_3C(0)
    , m_unk_44(0)
    , m_unk_5C(-1)
    , m_unk_70(isMenuLevel)
    , m_unk_71(false)
    , m_player(NULL)
    , m_playerComponent(NULL)
    , m_gameCamera(NULL)
    , m_firstWaypoint(NULL)
    , m_unk_84(-1)
    , m_unk_90(0.0f)
    , m_unk_94(0.0f)
    , m_unk_98(0)
    , m_collisionManager(NULL)
    , m_zonesManager(NULL)
    , m_weaponManager(new CWeaponManager())
    , m_unk_D0(0)
    , m_unk_D4(0)
    , m_unk_148(0)
    , m_unk_168(false)
    , m_unk_16A(true)
    , m_componentLevelProperties(NULL)
    , m_downScale(1.0f)
    , m_postEffects(NULL)
    , m_unk_17C(-1)
    , m_unk_180(0)
    , m_unk_184(0)
    , m_unk_188(0)
    , m_unk_19C(false)
    , m_gameObjectManager(NULL)
    , m_unk_1D8(FIRST_REPLICATED_OBJECT)
    , m_unk_250(0)
    , m_unk_254(15)
    , m_unk_330(true)
    , m_unk_334(-1)
    , m_isReloading(false)
    , m_unk_394(0)
    , m_unk_398(0)
{
    SAFE_DELETE(m_instance);
    m_instance = this;

    m_gameObjectManager = new CGameObjectManager();
    EnemySoundsManager::GetInstance();

    m_unk_50 = true;
    m_unk_51 = true;
    m_unk_52 = false;
    m_unk_58 = false;
    m_unk_59 = true;
    m_unk_5A = true;
    m_unk_5B = false;
    m_unk_150.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_unk_160 = 0.0f;
    m_unk_164 = 0;
    CSpawnPointObject::startPointSet[0] = 0;
    m_unk_120 = 0;
    m_unk_124 = 0;
    m_unk_128 = 0;
    m_unk_CC = false;
    m_unk_140 = 0;

    void *aiTemplate = m_gameObjectManager->GetComponentTemplateFromObject(13502, 0x16);
    new CAIController(aiTemplate);
    new CLuaScriptManager();
    m_postEffects = new PostEffects(g_sceneManager);
    m_lensFlareSceneNode = NULL;
    EnableGyroscope(CGameSettings::GetInstance()->m_unk_60);
}

void CLevel::Reset()
{
    m_pickupManager.Reset();
    m_unk_250 = 0;
    m_unk_254 = 15;
    m_unk_1F4 = false;
    m_unk_16A = true;
    ILevelPool::Reset();

    CZonesManager *zones = CZonesManager::GetInstance();
    for (std::vector<CZone *>::iterator zone = zones->m_unk_24.begin(); zone != zones->m_unk_24.end(); ++zone)
        (*zone)->Reset();

    StopPostEffect(false, -1);
    m_unk_150.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_unk_160 = 0.0f;
    m_unk_164 = 0;
    CCameraShaker::GetInstance()->Reset();
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->EnableSniperMode(false);
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomOut();
}

void CLevel::UpdatePostEffect(int dtMs)
{
    if (m_unk_17C == -1)
        return;

    float elapsed = static_cast<float>(m_unk_180) * 0.001f;
    if (m_unk_17C == 0)
        UpdatePostEffect_Hurt(elapsed, false);
    else if (m_unk_17C == 1)
        UpdatePostEffect_Hurt(elapsed, true);
    else if (m_unk_17C == 2)
        UpdatePostEffect_Flash(elapsed);
    else if (m_unk_17C == 3)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_7);
        reinterpret_cast<PostEffects::EffectParamLens *>(m_postEffects->m_unk_C[7])->m_unk_C = 1.6f;
    }
    else if (m_unk_17C == 4)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_8);
    }
    else if (m_unk_17C == 5)
        UpdatePostEffect_Shock(elapsed);
    else if (m_unk_17C == 6)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(10));
    }
    else if (m_unk_17C == 7)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(3));
    }
    else if (m_unk_17C == 8)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(12));
    }
    else if (m_unk_17C == 9)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(13));
    }
    else if (m_unk_17C == 10)
        m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(11));

    m_unk_180 += dtMs;
}

void CLevel::UpdatePostEffect_Shock(float elapsed)
{
    if (elapsed == 0.0f)
        m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_9);
    static_cast<PostEffects::EffectParamShockWave *>(m_postEffects->m_unk_C[9])->m_unk_10 = elapsed * 0.5f;
    if (elapsed >= 2.0f)
        StopPostEffect(false, -1);
}

void CLevel::StartFlash(int value)
{
    if (m_postEffects) {
        if (m_unk_17C != -1) {
            m_unk_184 = 0;
            m_unk_188 = 0;
            m_unk_17C = -1;
            m_postEffects->DesactivateEffect();
            if (!m_postEffects) {
                return;
            }
        }
        m_unk_17C = 2;
        m_unk_180 = 0;
    } else {
        m_unk_148 = value;
        m_unk_14C = 0xff;
    }
}

void CLevel::UpdatePostEffect_Hurt(float elapsed, bool strong)
{
    static float k_totalTime = strong ? 1.5f : 0.5f;
    static float k_minAmplitude = strong ? 0.001f : 0.002f;
    static float k_maxAmplitude = strong ? 0.01f : 0.008f;

    const float totalTime = k_totalTime;
    if (elapsed == 0.0f)
        m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_1);

    PostEffects::EffectParamRadialBlur *blur = static_cast<PostEffects::EffectParamRadialBlur *>(m_postEffects->m_unk_C[1]);
    float amplitude = k_maxAmplitude * sin(double(elapsed / totalTime * 3.1415927f));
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

void CLevel::UpdatePostEffect_Flash(float elapsed)
{
    if (elapsed == 0.0f)
        m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_5);
    PostEffects::EffectParamFlash *flash = static_cast<PostEffects::EffectParamFlash *>(m_postEffects->m_unk_C[5]);
    const float amount = elapsed / 6.0f * 2.0f - 1.0f;
    flash->m_unk_10.X = amount;
    flash->m_unk_10.Y = amount;
    flash->m_unk_10.Z = amount;
    if (elapsed >= 6.0f)
        StopPostEffect(false, -1);
}

void CLevel::QuitToMainMenu(bool enabled)
{
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    GS_MainMenuLoading *gS_MainMenuLoading = new GS_MainMenuLoading(0);
    Application::GetInstance()->m_gxStateStack.PushState(gS_MainMenuLoading);
    Application::GetInstance()->m_gxStateStack.ResetTouch();
    CGameSettings **gameSettings = static_cast<CGameSettings **>(&CGameSettings::Singleton);
    if (enabled) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
        }
        (*gameSettings)->m_unk_68 = 0;
    }
}

void CLevel::ProecessEndLevelRequest()
{
    if (!m_unk_168)
        return;
    m_unk_168 = false;

    if (m_unk_6C != "us_level_004.lvc")
        VoxSoundManager::GetInstance()->StopAllSounds(100);

    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(false);
    m_fingerSlideTrace.Reset();

    CZonesManager *zones = CZonesManager::GetInstance();
    for (std::vector<CZone *>::iterator zone = zones->m_unk_24.begin(); zone != zones->m_unk_24.end(); ++zone)
    {
        std::vector<CGameObject *> &objects = (*zone)->m_unk_54;
        for (std::vector<CGameObject *>::iterator object = objects.begin(); object != objects.end(); ++object)
        {
            if ((*object)->m_unk_F0)
                (*object)->m_unk_F0->EnableAutomat(false);
        }
    }

    if (m_unk_169)
    {
        CGameProgress *progress = CGameProgress::GetInstance();
        progress->m_upgradesManager.GiveRewardLevelWin(progress->m_unk_0);
        CGameProgress::GetInstance()->m_trophyManager.OnSpLevelSuccess();
        CGameProgress::GetInstance()->UpdateNextLevelStartingWeapons();
        if (m_unk_6C == "final_battle.lvc")
            CGameSettings::GetInstance()->m_unk_5D = true;
        CGameSettings::GetInstance()->IncreaseCompletedLevelsCounter();
        Menus::MakeSingleplayerSummary();
        FlashManager::GetInstance()->PushMenu("IgmSummaryScreen", false);
    }
    else
    {
        CGameProgress::GetInstance()->m_trophyManager.OnSpLevelFail();
        FailLevel();
    }
}

void CLevel::StartCinematic(const glitch::core::vector3df &target, float duration, bool canSkip)
{
    m_unk_18C = canSkip;
    m_unk_398 = Application::GetInstance()->m_unk_70;
    if (m_unk_71)
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomOut();
    VoxSoundManager::GetInstance()->OnStartCinematic();
    m_playerComponent->StartCinematic(target, duration);
    GetLevel()->ShowAllControls(false);
    GetLevel()->m_unk_52 = false;
    GetLevel()->StartCinematicEffect(consts.m_cinematicTime);
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(false);

    if (canSkip) {
        const float scale = FlashManager::GetInstance()->m_unk_B8;
        const int lineHeight = static_cast<int>(consts.m_cinematicLineHeight);
        int x;
        int y;
        FlashManager::GetInstance()->GetPosition("btn_skip", x, y);
        glitch::core::recti bounds(0, 0, 0, 0);
        FlashManager::GetInstance()->GetBounds(bounds, "btn_skip");
        const int height = bounds.LowerRightCorner.Y - bounds.UpperLeftCorner.Y;
        FlashManager::GetInstance()->SetPosition("btn_skip", x, g_ScreenH - lineHeight - (height >> 1) - static_cast<int>(5.0f / scale));

        float textOffset;
        const int language = Application::GetInstance()->m_unk_88;
        if (language == 6 || language == 1 || language == 4 || language == 8)
            textOffset = -30.0f;
        else if (language == 5 || language == 9)
            textOffset = -11.0f;
        else
            textOffset = -14.5f;

        FlashManager::GetInstance()->GetPosition("btn_skip", x, y);
        int textX;
        int textY;
        FlashManager::GetInstance()->GetPosition("txt_skip", textX, textY);
        FlashManager::GetInstance()->SetPosition("txt_skip", textX, static_cast<int>(textOffset / scale));
        FlashManager::GetInstance()->SetButtonVisible(10, true);
        FlashManager::GetInstance()->SetVisible("txt_skip", true, false);
    }

    CLuaScriptManager::GetInstance()->StartCinematic();
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideTextHint();
    m_pickupManager.SetBillboardsVisible(false);
    m_weaponManager->StopShooting(false);
    if (GetPlayerBaseComponent())
        static_cast<CPlayerBaseComponent *>(GetPlayerBaseComponent())->ClearHurtEffects();

    {
    CZonesManager *zones = CZonesManager::GetInstance();
    for (std::vector<CZone *>::iterator it = zones->m_unk_24.begin(); it != zones->m_unk_24.end(); ++it) {
        CZone *zone = *it;
        if (zone->m_unk_8C > 0) {
            for (std::vector<CGameObject *>::iterator object = zone->m_unk_54.begin(); object != zone->m_unk_54.end(); ++object) {
                CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>((*object)->GetComponent(0x2d));
                if (soldier)
                    soldier->StopShootSound();
            }
        }
    }
    }
}

CGameObject *CLevel::FindObject(int id)
{
    if (id == 0)
        return GetLevel()->m_player;

    CZonesManager *zones = CZonesManager::GetInstance();
    for (std::vector<CZone *>::iterator zone = zones->m_unk_24.begin(); zone != zones->m_unk_24.end(); ++zone) {
        if ((*zone)->m_unk_8C > 0) {
            CGameObject *object = (*zone)->FindObject(id);
            if (object)
                return object;
        }
    }
    for (std::vector<CZone *>::iterator zone = zones->m_unk_24.begin(); zone != zones->m_unk_24.end(); ++zone) {
        if ((*zone)->m_unk_8C <= 0) {
            CGameObject *object = (*zone)->FindObject(id);
            if (object)
                return object;
        }
    }
    return NULL;
}

CGameObject *CLevel::FindObjectInRooms(int id)
{
    CZonesManager *zones = CZonesManager::GetInstance();
    for (std::vector<CZone *>::iterator zone = zones->m_unk_24.begin(); zone != zones->m_unk_24.end(); ++zone) {
        CGameObject *object = (*zone)->FindObject(id);
        if (object)
            return object;
    }
    return NULL;
}

CSpawnPointObject *CLevel::FindSpawnPointInRooms(int id)
{
    CZonesManager *zones = CZonesManager::GetInstance();
    for (std::vector<CZone *>::iterator zone = zones->m_unk_24.begin(); zone != zones->m_unk_24.end(); ++zone) {
        CSpawnPointObject *spawnPoint = (*zone)->FindSpawnPoint(id);
        if (spawnPoint)
            return spawnPoint;
    }
    return NULL;
}

void CLevel::RestartLevel(bool fromCheckpoint)
{
    if (!fromCheckpoint) {
        Application::GetInstance()->DeleteSaveGame();
        CGameProgress::GetInstance()->m_unk_4 = 0;
        CGameProgress::GetInstance()->Save();
        m_unk_5C = -1;
    }
    m_unk_12C = NULL;
    SetZoneGroup(CGameProgress::GetInstance()->m_unk_4, true, false);

    GS_IngameLoading *loading = new GS_IngameLoading(true);
    loading->m_unk_14 = fromCheckpoint ? m_unk_84 : m_unk_88;
    Application::GetInstance()->m_gxStateStack.PushState(loading);

    if (static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->IsCrouching())
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ToggleCrouching();
}

void CLevel::SkipCinematic()
{
    if (m_unk_398 + 1750 > Application::GetInstance()->m_unk_70)
        return;
    CLuaScriptManager::GetInstance()->SkipCinematic();
    VoxSoundManager::GetInstance()->OnSkipCinematic();
    m_unk_18C = false;
}

void CLevel::StopCurrentMessage()
{
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    char *text = const_cast<char *>(m_unk_38.c_str());
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Stop(text, 0);
    FlashManager *flashManager = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(flashManager->GetHud())->HideDialog();
}

void CLevel::RemoveReplicatedObjectFromQueue(int id)
{
    if (m_replicatedObjects.empty())
        return;
    for (std::deque<ReplicatedObject>::iterator it = m_replicatedObjects.begin(); it != m_replicatedObjects.end();) {
        if (it->m_replicatedObject == id)
            it = m_replicatedObjects.erase(it);
        else
            ++it;
    }
}

void CLevel::ResetFog()
{
    if (m_componentLevelProperties) {
        SetFogColor(m_componentLevelProperties->m_color);
        SetFogDistance(m_componentLevelProperties->m_unk_C, m_componentLevelProperties->m_unk_10);
    }
}

void CLevel::EndCinematic(bool showControls)
{
    VoxSoundManager::GetInstance()->OnStopCinematic();
    m_playerComponent->EndCinematic();
    if (showControls)
        GetLevel()->ShowAllControls(true);
    GetLevel()->m_unk_52 = false;
    GetLevel()->EndCinematicEffect(consts.m_cinematicTime);
    if (!GetLevel()->m_weaponManager->CurrentWeaponIsSniper())
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(true);
    else
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->EnableSniperMode(true);
    FlashManager::GetInstance()->SetButtonVisible(10, false);
    CLuaScriptManager::GetInstance()->EndCinematic();
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideTextHint();
    GetLevel()->m_pickupManager.SetBillboardsVisible(true);
    m_unk_18C = false;
}

void CLevel::removeLight(CLightComponent *light)
{
    std::vector<CLightComponent *>::iterator it = std::find(m_unk_244.begin(), m_unk_244.end(), light);
    if (it != m_unk_244.end())
        m_unk_244.erase(it);
}

void CLevel::addLight(CLightComponent *lightComponent)
{
    m_unk_244.push_back(lightComponent);
}

int CLevel::AddReplicatedObject(CGameObject *)
{
    const int id = m_unk_1D8++;
    if (m_unk_1D8 >= LAST_REPLICATED_OBJECT)
        m_unk_1D8 = FIRST_REPLICATED_OBJECT;
    m_replicatedObjects.push_front(ReplicatedObject(id, S_GetTime()));
    return id;
}

void CLevel::ShowInteractButton(bool enabled, int value)
{
    if (value == 2) {
        FlashManager *flashManager = FlashManager::GetInstance();
        static_cast<Menus::HudState *>(flashManager->GetHud())->SlomoButtonShouldInteract(enabled);
    }
}

void CLevel::HideMessages()
{
    FlashManager *flashManager = FlashManager::GetInstance();
    if (flashManager->GetHud()) {
        flashManager = FlashManager::GetInstance();
        static_cast<Menus::HudState *>(flashManager->GetHud())->HideTextHint();
        flashManager = FlashManager::GetInstance();
        static_cast<Menus::HudState *>(flashManager->GetHud())->HideDialog();
    }
    m_unk_120 = 0;
    m_unk_124 = 0;
}

bool CLevel::VisibilityCheck(glitch::core::vector3df start, CZone *startZone, glitch::core::vector3df end, CZone *endZone, bool ignoreGlass, bool checkObjects)
{
    ECollisionTypes type;
    if (startZone && endZone && startZone->m_unk_F8.empty() && endZone->m_unk_F8.empty()) {
        std::vector<CZone *> zones;
        std::vector<glitch::core::vector3df> points;
        if (startZone->CheckChangedZone(start, end, zones, points, NULL) != endZone)
            return false;
        glitch::core::vector3df position;
        glitch::core::triangle3df triangle;
        return !m_collisionManager->CollideRayWithZones(start, end, position, triangle, type, ignoreGlass, zones, points, checkObjects);
    }
    else {
        glitch::core::vector3df position;
        glitch::core::triangle3df triangle;
        return !m_collisionManager->CollideRayWithWorld(start, end, position, triangle, type, ignoreGlass, checkObjects);
    }
}

glitch::core::recti CLevel::GetDownScaleViewport()
{
    float amount = GetDeviceScaleFactor();
    amount = amount * m_downScale;
    int number = g_ScreenH;
    int number2 = g_ScreenW;
    return glitch::core::recti(0, 0, static_cast<int>(static_cast<float>(number2) * amount), static_cast<int>(static_cast<float>(number) * amount));
}

void CLevel::EnableSkybox(int id, bool enable)
{
    for (int i = 0; i < m_unk_1E8.size(); ++i) {
        if (m_unk_1E8[i].first == id)
            m_unk_1E8[i].second->setVisible(enable);
    }
}

void CLevel::ShowStatusMessage(const char *name)
{
    if (name[0] == 0) {
        m_unk_12C = NULL;
        return;
    }
    Application *application = Application::GetInstance();
    application->m_unk_44 = application->m_unk_4C;
    const int id = Application::GetInstance()->m_unk_44->GetStringIdFromName(name);
    if (id >= 0) {
        CStrings *strings = Application::GetInstance()->m_unk_44;
        m_unk_12C = strings->m_unk_0 + strings->m_unk_4[id];
    } else {
        m_unk_12C = NULL;
    }
    application = Application::GetInstance();
    application->m_unk_44 = application->m_unk_48;
}

glitch::core::vector3df CLevel::GenDirectionToSun()
{
    if (m_lensFlareSceneNode)
        return glitch::core::vector3df(m_lensFlareSceneNode->m_initialPos).normalize();
    return glitch::core::vector3df(0.3f, 0.4f, 1.0f).normalize();
}

CGameObject *CLevel::FindObjectInRoom(int value, CZone *zone)
{
    return zone->FindObject(value);
}

void CLevel::FailLevel()
{
    if (FlashManager::GetInstance()) {
        FlashManager *flashManager = FlashManager::GetInstance();
        if (flashManager->GetHud()) {
            FlashManager *flashManager2 = FlashManager::GetInstance();
            FlashEventableObject *flashEventableObject = static_cast<Menus::HudState *>(flashManager2->GetHud())->GetButton(2);
            if (flashEventableObject) {
                flashEventableObject->SetState(4);
            }
        }
    }
    GS_MissionFailed *gS_MissionFailed = new GS_MissionFailed;
    Application::GetInstance()->m_gxStateStack.PushState(gS_MissionFailed);
}

bool CLevel::RayCollision(const glitch::core::vector3df &vector3df2, const glitch::core::vector3df &vector3df3, glitch::core::vector3df &vector3df4, glitch::core::triangle3df &triangle3df2, ECollisionTypes &eCollisionTypes, bool enabled, bool enabled2)
{
    CCollisionManager *collisionManager = m_collisionManager;
    return collisionManager->CollideRayWithWorld(vector3df2, vector3df3, vector3df4, triangle3df2, eCollisionTypes, enabled, enabled2);
}

void CLevel::UpdateLensFlare(int deltaTime)
{
    if (!m_lensFlareSceneNode)
        return;

    int alpha = 0;
    if (g_device->m_unk_1C->m_cameraSceneNode) {
        glitch::core::line3df ray;
        ray.start = g_device->m_unk_1C->m_cameraSceneNode->getAbsolutePosition();
        ray.end = m_lensFlareSceneNode->getAbsolutePosition();
        glitch::core::position2d<int> screen;
        if (m_instance->GetScreenCoordinatesFrom3DPosition(ray.end, screen.X, screen.Y)) {
            const int distanceX = std::min(screen.X, g_ScreenW - screen.X);
            const int distanceY = std::min(screen.Y, g_ScreenH - screen.Y);
            const int distance = std::min(distanceX, distanceY);
            if (distance > 0) {
                glitch::core::vector3df position;
                glitch::core::triangle3df triangle;
                ECollisionTypes type;
                if (!CollisionCheck(ray.start, m_zonesManager->m_unk_0, ray.end, position, triangle, type, true))
                    alpha = std::min(distance * 255 / 60, 255);
            }
        }
    }

    if (m_unk_1E0 < alpha)
        m_unk_1E0 = std::min(m_unk_1E0 + deltaTime * 255 / 300, alpha);
    else if (m_unk_1E0 > alpha)
        m_unk_1E0 = std::max(m_unk_1E0 - deltaTime * 255 / 300, alpha);
    m_lensFlareSceneNode->SetAlpha(m_unk_1E0);
}

bool CLevel::CollisionCheck(glitch::core::vector3df start, CZone *zone, glitch::core::vector3df end, glitch::core::vector3df &position, glitch::core::triangle3df &triangle, ECollisionTypes &type, bool ignoreGlass)
{
    if (zone && zone->m_unk_F8.empty()) {
        std::vector<CZone *> zones;
        std::vector<glitch::core::vector3df> points;
        zone->CheckChangedZone(start, end, zones, points, NULL);
        return m_collisionManager->CollideRayWithZones(start, end, position, triangle, type, ignoreGlass, zones, points, true);
    }
    return m_collisionManager->CollideRayWithWorld(start, end, position, triangle, type, ignoreGlass, true);
}

void CLevel::ShowAllControls(bool enabled)
{
    FlashManager *flashManager;
    if (enabled) {
        flashManager = FlashManager::GetInstance();
        static_cast<Menus::HudState *>(flashManager->GetHud())->ShowAll();
        return;
    }
    flashManager = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(flashManager->GetHud())->HideAll();
}

void CLevel::StartAlphaFadeing(glitch::video::SColorf color, int duration)
{
    m_unk_150.set(color.m_unk_0, color.m_unk_4, color.m_unk_8);
    m_unk_160 = color.m_unk_C;
    m_unk_164 = duration;
    m_fingerSlideTrace.SetFadingOut(true);
}

void CLevel::StartFade(int value, int value2)
{
    m_unk_A8 = value;
    m_unk_A4 = value2;
    m_unk_A0 = value2;
    m_fingerSlideTrace.SetFadingOut(1);
}

void CLevel::HideFingerSlideTrace()
{
    m_fingerSlideTrace.Reset();
}

IComponent *CLevel::GetPlayerBaseComponent()
{
    CGameObject *gameObject = m_player;
    if (gameObject) {
        return gameObject->GetComponent(0x1d);
    }
    return 0;
}

void CLevel::StopPostEffect(bool enabled, int value)
{
    if (m_postEffects && (value == -1 || m_unk_17C == value)) {
        m_unk_184 = 0;
        m_unk_188 = 0;
        m_unk_17C = -1;
        m_postEffects->DesactivateEffect();
    }
}

void CLevel::SetFogColor(const glitch::video::SColor &color)
{
    m_fogColor = color;

    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
    CGlobalMaterialParameters *parameters = reinterpret_cast<CGlobalMaterialParameters *>(
        driver->m_globalMaterialParameterManager);
    parameters->setParameter(driver->m_unk_D2[0], 0, color);
}

void CLevel::SetFogDistance(float nearDistance, float farDistance)
{
    m_unk_64 = nearDistance;
    m_unk_68 = farDistance;

    glitch::core::vector2df fogRange = {nearDistance, farDistance};
    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
    CGlobalMaterialParameters *parameters = reinterpret_cast<CGlobalMaterialParameters *>(
        driver->m_globalMaterialParameterManager);
    parameters->setParameter(static_cast<unsigned short>(driver->m_unk_D2[0] + 2), 0, fogRange);
}

bool CLevel::LoadInterface(glitch::io::IReadFile *file)
{
    int interfaceHeader;
    int entryCount;
    file->read(&interfaceHeader, 4);
    file->read(&entryCount, 4);

    m_unk_324.clear();
    for (int index = 0; index < entryCount; ++index) {
        glitch::core::position2d<int> entry;
        file->read(&entry, 8);
        m_unk_324.push_back(entry);
    }

    return interfaceHeader == 0x13;
}

CLightComponent *CLevel::getLight(int index)
{
    return m_unk_244[index];
}

int CLevel::getLightsCount()
{
    return static_cast<int>(m_unk_244.size());
}

void CLevel::SetTarget(const glitch::core::vector3df &target)
{
    m_unk_19C = true;
    m_unk_1A0 = target;
}

void CLevel::SetRestarting(bool restarting)
{
    m_isRestarting = restarting;
}

bool CLevel::IsRestarting()
{
    return m_isRestarting;
}

CGameObject *CLevel::GetPlayer()
{
    return m_player;
}

float CLevel::GetFadeFar() const
{
    if (!m_componentLevelProperties)
        return 1000.0f;
    return m_componentLevelProperties->m_unk_18;
}

float CLevel::GetFadeNear() const
{
    if (!m_componentLevelProperties)
        return 100.0f;
    return m_componentLevelProperties->m_unk_14;
}

void CLevel::RemoveTarget()
{
    m_unk_19C = false;
}

void CLevel::SetEffectBrightnessParams(float brightness)
{
    if (m_unk_17C != 10)
        return;

    PostEffects::EffectParamBrightness *effect =
        static_cast<PostEffects::EffectParamBrightness *>(
            static_cast<PostEffects::EffectParam *>(m_postEffects->m_unk_C[11]));
    effect->m_unk_8 = brightness > 0.1f ? brightness : 0.1f;
}

void CLevel::SetEffectDesaturateParams(float amount)
{
    if (m_unk_17C != 6)
        return;
    static_cast<PostEffects::EffectParamDesaturate *>(m_postEffects->m_unk_C[10])->m_unk_8 = amount;
}

void CLevel::StartPostEffect(int value)
{
    if (m_postEffects) {
        m_unk_17C = value;
        m_unk_180 = 0;
    }
}

float CLevel::GetDownScale()
{
    return m_downScale;
}

void CLevel::SetDownScale(float value)
{
    m_downScale = value;
}

PlayerComponent *CLevel::GetPlayerComponent()
{
    return m_playerComponent;
}

void CLevel::SetFirstWaypoint(CWayPointObject *value)
{
    m_firstWaypoint = value;
}

CZonesManager *CLevel::GetZonesManager()
{
    return m_zonesManager;
}

void CLevel::UpdateCinematcTimer(int deltaTime)
{
    if (m_unk_98 == 0)
        m_unk_90 = m_unk_94;
    else if (m_unk_90 < m_unk_94)
        m_unk_90 = std::min(m_unk_90 + static_cast<float>(deltaTime) / m_unk_98, m_unk_94);
    else if (m_unk_90 > m_unk_94)
        m_unk_90 = std::max(m_unk_94, m_unk_90 - static_cast<float>(deltaTime) / m_unk_98);
}

int CLevel::GetCinematicAlpha()
{
    return static_cast<int>((1.0f - m_unk_90) * 255.0f);
}

int CLevel::GetCinematicLineHeight()
{
    return static_cast<int>(consts.m_cinematicLineHeight * m_unk_90);
}

void CLevel::EndCinematicEffect(int value)
{
    m_unk_94 = 0.0f;
    m_unk_98 = value;
}

void CLevel::RequestEndLevel(bool enabled)
{
    m_unk_168 = 1;
    m_unk_169 = enabled;
}

void CLevel::UpdateFadeAlpha(int deltaTime)
{
    if (m_unk_164 == 0)
        m_unk_150.m_unk_C = m_unk_160;
    else if (m_unk_150.m_unk_C < m_unk_160)
        m_unk_150.m_unk_C = std::min(m_unk_150.m_unk_C + static_cast<float>(deltaTime) / m_unk_164, m_unk_160);
    else if (m_unk_150.m_unk_C > m_unk_160)
        m_unk_150.m_unk_C = std::max(m_unk_150.m_unk_C - static_cast<float>(deltaTime) / m_unk_164, m_unk_160);
}

CLevel *CLevel::GetLevel()
{
    return m_instance;
}
