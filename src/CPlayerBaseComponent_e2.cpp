#include "game/CPlayerBaseComponent.h"
#include "game/CComponentPlayerBaseComponent.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/triangle3d.h"

const char **GetFootstepSoundEvent(int, bool);

struct MaterialSound {
    int material;
    const char *footstep;
    const char *roll;
};

extern MaterialSound g_00559b00[19];

void CPlayerBaseComponent::PlayJumpStartSound()
{
    int material = IComponent::m_gameObject->m_unk_44;
    for (int index = 0; index < 19; ++index) {
        if (g_00559b00[index].material != material)
            continue;

        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        const char *sound = g_00559b00[index].footstep;
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play(sound, position, 0, false);
    }
}

void CPlayerBaseComponent::PlayFootstepSound()
{
    glitch::core::vector3df position = IComponent::m_gameObject->m_unk_58;
    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle = {
        glitch::core::vector3df(0.0f, 0.0f, 0.0f),
        glitch::core::vector3df(0.0f, 0.0f, 0.0f),
        glitch::core::vector3df(0.0f, 0.0f, 0.0f)
    };
    glitch::core::vector3df end(position.X + 0.0f, position.Y + 0.0f,
                                 position.Z - 50.0f);
    ECollisionTypes material;
    CZone *zone = IComponent::m_gameObject->m_unk_CC;
    CLevel::GetLevel()->CollisionCheck(position, zone, end, hit, triangle,
                                       material, true);
    IComponent::m_gameObject->m_unk_44 = material;

    const char *sound = *GetFootstepSoundEvent(static_cast<int>(material), false);
    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->PlayEvent(sound, position, 0);
}

void CPlayerBaseComponent::ClearHurtEffects()
{
    m_unk_2C = 0;
    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    if (VoxSoundManager::Singleton->IsPlaying("sfx_blood_screen_start_loop")) {
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Stop("sfx_blood_screen_start_loop", 0);
    }
}

void CPlayerBaseComponent::RegenerateHealth(int elapsed)
{
    if (IComponent::m_gameObject->IsDead())
        return;

    float maximumHealth = m_gameObject->GetMaxHealth();
    float amount = static_cast<float>(elapsed) *
                   m_componentPlayerBaseComponent->m_unk_4 * 0.001f;
    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    int settingsType = CGameSettings::Singleton->m_unk_58;
    if (settingsType == 2)
        amount *= 0.9f;
    else if (settingsType == 3)
        amount *= 0.5f;

    m_unk_24 -= elapsed;
    if (!(m_gameObject->GetHealth() < maximumHealth) || m_unk_24 >= 0)
        return;

    float health = m_gameObject->GetHealth();
    m_gameObject->SetHealth(health + amount);
    if (maximumHealth < m_gameObject->GetHealth()) {
        m_gameObject->SetHealth(maximumHealth);
        ClearHurtEffects();
    }
}

int CPlayerBaseComponent::GetType() const
{
    return 0x1D;
}
