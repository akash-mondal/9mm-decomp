#include "game/CPlayerBaseComponent.h"
#include "game/FlashManager.h"
#include "Menus/HudState.h"
#include "game/CLevel.h"
#include "game/PlayerComponent.h"
#include "game/CGameObject.h"
#include "game/CHealthComponent.h"
#include "game/CGameCamera.h"
#include "game/CBulletTime.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/triangle3d.h"

int getRand(int, int);

struct MaterialSound {
    int material;
    const char *footstep;
    const char *roll;
};
extern MaterialSound g_00559b00[19];
extern MaterialSound g_00559a00[19];

void CPlayerBaseComponent::StartRandomHurtEffect()
{
    if (static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_DA)
        return;
    CLevel::GetLevel();
    if (CLevel::s_bHideInterface)
        return;
    FlashCharacter *effects[] = {&m_unk_38, &m_unk_64, &m_unk_90};
    int *timers[] = {&m_unk_60, &m_unk_8C, &m_unk_B8};
    switch (m_unk_2C) {
    case 0: {
        int index = getRand(0, 2);
        FlashCharacter *effect = effects[index];
        effect->SetVisible(true);
        effect->GotoFrame(0, true);
        *timers[index] = 2000;
        m_unk_2C = 1;
        break;
    }
    case 1: {
        int freeIndex = getRand(0, 1);
        for (int index = 0; index < 3; ++index) {
            if (*timers[index] == 0) {
                if (freeIndex == 0) {
                    *timers[index] = 2000;
                    FlashCharacter *effect = effects[index];
                    effect->SetVisible(true);
                    effect->GotoFrame(0, true);
                    break;
                }
                --freeIndex;
            }
        }
        m_unk_2C = 2;
        break;
    }
    case 2:
        for (int index = 0; index < 3; ++index) {
            if (*timers[index] == 0) {
                *timers[index] = 2000;
                FlashCharacter *effect = effects[index];
                effect->SetVisible(true);
                effect->GotoFrame(0, true);
                m_unk_2C = 3;
                return;
            }
        }
        break;
    case 3:
        *timers[getRand(0, 2)] = 2000;
        m_unk_2C = 3;
        break;
    }
}

void CPlayerBaseComponent::UpdateHurtEffects()
{
    if (!CBulletTime::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 16, "../../src/Game/Gameplay/BulletTime.h");
    int elapsed = CBulletTime::Singleton->GetTimeDelta();
    FlashCharacter *effects[] = {&m_unk_38, &m_unk_64, &m_unk_90};
    int *timers[] = {&m_unk_60, &m_unk_8C, &m_unk_B8};
    for (int index = 0; index < 3; ++index) {
        if (*timers[index] == 0)
            continue;
        *timers[index] -= elapsed;
        if (*timers[index] >= 0) {
            if (!static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_DA) {
                CLevel::GetLevel();
                if (!CLevel::s_bHideInterface)
                    continue;
            }
        }
        *timers[index] = 0;
        m_unk_2C = m_unk_2C > 4 ? 3 : (m_unk_2C > 0 ? m_unk_2C - 1 : 0);
        effects[index]->SetVisible(false);
    }

    float maximumHealth = IComponent::m_gameObject->m_healthComponent->GetMaxHealth();
    float health = IComponent::m_gameObject->m_healthComponent->m_unk_14;
    if (!FlashManager::GetInstance()->GetHud())
        return;
    int alpha = 0;
    if (!IComponent::m_gameObject->IsDead()) {
        bool show = true;
        if (static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_DA)
            show = CLevel::GetLevel()->GetPlayerComponent()->m_gameCamera->GetCameraState() == 5;
        if (show) {
            CLevel::GetLevel();
            if (!CLevel::s_bHideInterface) {
                float healthRatio = health / maximumHealth;
                if (healthRatio < 0.7f)
                    alpha = static_cast<int>((0.7f - healthRatio) * 364.2857f);
            }
        }
    }
    if (m_unk_10C != alpha) {
        m_unk_10C = alpha;
        m_unk_BC.SetVisible(alpha > 0);
        m_unk_BC.SetAlpha(static_cast<float>(alpha) / 255.0f);
    }
}

void CPlayerBaseComponent::PlayBodyRollSound()
{
    glitch::core::vector3df start = IComponent::m_gameObject->m_unk_58;
    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle = {
        glitch::core::vector3df(0.0f, 0.0f, 0.0f),
        glitch::core::vector3df(0.0f, 0.0f, 0.0f),
        glitch::core::vector3df(0.0f, 0.0f, 0.0f)
    };
    glitch::core::vector3df end(start.X + 0.0f, start.Y + 0.0f, start.Z - 40.0f);
    ECollisionTypes material;
    CZone *zone = IComponent::m_gameObject->m_unk_CC;
    CLevel::GetLevel()->CollisionCheck(start, zone, end, hit, triangle, material, true);
    IComponent::m_gameObject->m_unk_44 = material;
    for (int index = 0; index < 19; ++index) {
        if (g_00559b00[index].material == material) {
            glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
            const char *sound = g_00559b00[index].roll;
            if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play(sound, position, 0, false);
        }
    }
}

void CPlayerBaseComponent::UpdateBase(int elapsed)
{
    RegenerateHealth(elapsed);
    UpdateHurtEffects();
    if (!m_unk_E4.IsPlaying())
        m_unk_E4.SetVisible(false);
    if (m_unk_10 > 0) {
        m_unk_1C += elapsed;
        m_unk_10 -= elapsed;
        if (m_unk_1C > m_unk_18) {
            for (int index = 0; index < 19; ++index) {
                if (m_unk_14 == g_00559a00[index].material) {
                    glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
                    const char *sound = g_00559a00[index].footstep;
                    if (!VoxSoundManager::Singleton)
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
                    VoxSoundManager::Singleton->PlayEvent(sound, position, 0);
                    m_unk_1C = 0;
                }
            }
        }
    }
    if (static_cast<unsigned int>(m_unk_2C) - 2u < 2u) {
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        if (!VoxSoundManager::Singleton->IsPlaying("sfx_blood_screen_start_loop")) {
            glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
            if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play("sfx_blood_screen_start_loop", position, 1000, false);
        }
    } else {
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        if (VoxSoundManager::Singleton->IsPlaying("sfx_blood_screen_start_loop")) {
            if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Stop("sfx_blood_screen_start_loop", 1000);
        }
    }
}
