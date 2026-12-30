#include "game/CLevel.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CBulletTime.h"
#include "game/CLuaScriptManager.h"
#include "game/CAIController.h"
#include "game/CZonesManager.h"
#include "game/CSpawnPointObject.h"
#include "game/CCollisionManager.h"
#include "game/CGameCamera.h"
#include "game/PlayerComponent.h"
#include "game/CWeaponManager.h"
#include "game/QuickTapMinigame.h"
#include "game/CCameraShaker.h"
#include "game/EnemySoundsManager.h"
#include "game/VoxSoundManager.h"
#include "game/FlashManager.h"
#include "Menus/HudState.h"
#include "game/PostEffects.h"
#include "game/MpManager.h"
#include <cmath>
#include <cstdio>

bool IsHighGraphicsDevice();

namespace {
template<class T>
T *LevelSingleton(T *&singleton, int line, const char *file)
{
    if (!singleton)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", line, file);
    return singleton;
}
}

void CLevel::Update()
{
    if (m_instance->m_postEffects) {
        m_instance->m_unk_17C = 10;
        m_instance->m_unk_180 = 0;
    }
    float brightness = LevelSingleton(CGameSettings::Singleton, 53, "../../src/GameSettings.h")->m_unk_70;
    if (m_instance->m_unk_17C == 10) {
        PostEffects::EffectParamBrightness *effect = static_cast<PostEffects::EffectParamBrightness *>(
            static_cast<PostEffects::EffectParam *>(m_instance->m_postEffects->m_unk_C[11]));
        effect->m_unk_8 = brightness > 0.1f ? brightness : 0.1f;
    }
    float realDelta = static_cast<float>(Application::GetInstance()->m_unk_74);
    m_unk_30 = static_cast<int>(static_cast<float>(m_unk_30) + realDelta);
    LevelSingleton(CBulletTime::Singleton, 16, "../../src/Game/Gameplay/BulletTime.h")->Update(realDelta);
    float gameDeltaFloat = static_cast<float>(LevelSingleton(CBulletTime::Singleton, 16,
        "../../src/Game/Gameplay/BulletTime.h")->GetTimeDelta());
    int gameDelta = static_cast<int>(gameDeltaFloat);
    LevelSingleton(CLuaScriptManager::Singleton, 163, "../../src/Gameplay/Core/Scripts/LuaScript.h")->Update(gameDelta);
    while (m_unk_394 > 0) {
        CSpawnPointObject *spawn = m_instance->FindSpawnPointInRooms(m_unk_394);
        m_unk_394 = 0;
        if (spawn)
            spawn->SpawnedHere();
    }
    if (m_unk_52 && m_unk_54 > 0)
        m_unk_54 = static_cast<int>(static_cast<float>(m_unk_54) - realDelta);
    if (m_unk_A0 > 0)
        m_unk_A0 = static_cast<int>(static_cast<float>(m_unk_A0) - realDelta);
    int realDeltaInt = static_cast<int>(realDelta);
    LevelSingleton(CAIController::Singleton, 39, "../../src/Gameplay/Core/AI/AIController.h")->Update(realDeltaInt);
    LevelSingleton(CZonesManager::Singleton, 86, "../../src/Gameplay/Core/Zones/ZonesManager.h")->Update(gameDeltaFloat);
    ILevelPool::Update(gameDelta);
    if (!m_unk_70) {
        m_collisionManager->ForceCheckZone(m_player->m_unk_CC);
        m_player->Update(gameDelta);
        m_collisionManager->ForceCheckZone(0);
    }
    m_gameCamera->Update(gameDelta);
    if (!m_unk_70)
        m_weaponManager->Update(gameDelta);
    UpdateLensFlare(gameDelta);
    m_pickupManager.Update(gameDelta);
    if (!m_unk_70)
        LevelSingleton(QuickTapMinigame::Singleton, 18, "../../src/Game/Gameplay/QuickTapMinigame.h")->Update(gameDelta);
    CCameraShaker::GetInstance()->UpdateCamera(gameDelta);
    if (!m_unk_70) {
        EnemySoundsManager::GetInstance()->Update(gameDelta);
        LevelSingleton(VoxSoundManager::Singleton, 61, "../../src/IO/Audio/VoxSoundManager.h")->Update(gameDelta);
    }
    m_fingerSlideTrace.Update(gameDelta);
    UpdateCinematcTimer(realDeltaInt);
    if (m_unk_120 > 0) {
        m_unk_120 = static_cast<int>(static_cast<float>(m_unk_120) - realDelta);
        if (m_unk_120 <= 0) {
            m_unk_120 = 0;
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideDialog();
        }
    }
    if (m_unk_124 > 0) {
        m_unk_124 = static_cast<int>(static_cast<float>(m_unk_124) - realDelta);
        if (m_unk_124 <= 0) {
            m_unk_124 = 0;
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideTextHint();
        }
    }
    if (m_unk_128 > 0) {
        int remaining = static_cast<int>(static_cast<float>(m_unk_128) - realDelta);
        m_unk_128 = remaining > 0 ? remaining : 0;
    }
    if (IsHighGraphicsDevice()) {
        float movementX = m_playerComponent->CPlayerControl::m_unk_C;
        float movementY = m_playerComponent->CPlayerControl::m_unk_10;
        float blur = (std::sqrt(movementX * movementX + movementY * movementY) - 1.0f) * 0.2f;
        float sprintBlur = 0.0f;
        if (m_playerComponent->IsSprinting())
            sprintBlur = (1.0f - m_gameCamera->m_unk_264) * 1.5f;
        if (sprintBlur > blur)
            blur = sprintBlur;
        if (!(blur < 1.0f))
            blur = 1.0f;
        bool updateBlur = true;
        if (blur > 0.0f) {
            if (m_unk_17C == -1 && m_postEffects) {
                m_unk_17C = 4;
                m_unk_180 = 0;
            }
        } else if (m_postEffects) {
            if (m_unk_17C != 4) {
                updateBlur = false;
            } else {
                m_unk_184 = 0;
                m_unk_188 = 0;
                m_unk_17C = -1;
                m_postEffects->DesactivateEffect();
            }
        }
        if (updateBlur && m_unk_17C == 4) {
            float scale = blur * -0.5f + 0.5f;
            PostEffects::EffectParamRadialBlur *effect = static_cast<PostEffects::EffectParamRadialBlur *>(
                static_cast<PostEffects::EffectParam *>(m_postEffects->m_unk_C[8]));
            effect->m_unk_10 = scale * scale;
        }
    }
    UpdatePostEffect(gameDelta);
    UpdateFadeAlpha(gameDelta);
    UpdateAmbientSounds(realDeltaInt);
    m_collisionManager->Debug();
    if (LevelSingleton(MpManager::Singleton, 110, "../../src/MultiplayerManager/MpManager.h")->IsMultiplayerGame()) {
        if (LevelSingleton(MpManager::Singleton, 110, "../../src/MultiplayerManager/MpManager.h")->IsServer())
            UpdateReplicatedObjects();
    }
}
