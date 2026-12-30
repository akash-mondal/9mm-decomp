#include "game/RemotePlayerComponent.h"
#include "game/CBulletTime.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "game/CLevel.h"
#include "game/CWeaponComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include <math.h>
#include <stdio.h>

struct WeaponAnimationGroup
{
    char pad_0[8];
    const char *m_animationName;
    char pad_C[12];
};

struct MaterialJumpEvent
{
    int m_material;
    const char *m_sound;
    const char *m_rollSound;
};

extern WeaponAnimationGroup *g_0051498c;
extern const char **g_00514998;
extern MaterialJumpEvent g_00559d20[19];

namespace {

extern const char *const MP_DEATH_ANIMS[16];

}

int getRand(int, int);
int random(int);

extern "C" void RemotePlayerComponentC2(RemotePlayerComponent *, CGameObject *);
#pragma redefine_extname RemotePlayerComponentC2 __ZN21RemotePlayerComponentC2EP11CGameObject

extern "C" void RemotePlayerComponentC1(RemotePlayerComponent *, CGameObject *);
#pragma redefine_extname RemotePlayerComponentC1 __ZN21RemotePlayerComponentC1EP11CGameObject

extern "C" void RemotePlayerComponentC1(RemotePlayerComponent *self, CGameObject *gameObject)
{
    RemotePlayerComponentC2(self, gameObject);
}

template <>
std::deque<std::pair<glitch::core::vector3df, int>,
           std::allocator<std::pair<glitch::core::vector3df, int> > >::~deque()
    ;

template <>
std::deque<std::pair<float, int>, std::allocator<std::pair<float, int> > >::~deque()
    ;

RemotePlayerComponent::~RemotePlayerComponent()
{
    if (m_gameObject) {
        delete m_gameObject;
        m_gameObject = 0;
    }
}

void RemotePlayerComponent::ReceiveDamage(const CDamage &)
{
    if (IComponent::m_gameObject->IsDead())
        return;

    if (!m_playerAnimationComponent->HurtAnimRunning()) {
        int weaponGroup = m_weaponComponent->m_componentWeapon->m_unk_8;
        int choice = random(2);
        const char *animationName = g_00514998[choice + weaponGroup * 2];
        m_playerAnimationComponent->HurtAnimStart(animationName, false, 1.0f, 1.0f);
    }
    PlayHurtSound();
}

void RemotePlayerComponent::Die(int deathAnimation)
{
    m_playerAnimationComponent->StateAnimStop(0x80);
    m_playerAnimationComponent->CommonAnimStart(
        MP_DEATH_ANIMS[deathAnimation], false, 1.0f, 300);
    if (m_weaponComponent) {
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }
    PlayDeathSound();
}

void RemotePlayerComponent::PlayDeathSound() const
{
    std::string sounds[2] = {"sfx_mc_death_1_mp", "sfx_mc_death_2_mp"};
    int soundIndex = getRand(0, 1);
    const char *sound = sounds[soundIndex].c_str();

    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(
        sound, IComponent::m_gameObject->m_unk_58, 0, false);
}

void RemotePlayerComponent::StartJumpShoot(glitch::core::vector2df &direction)
{
    m_unk_70 = true;
    m_playerAnimationComponent->StateAnimStop(400);
    m_playerAnimationComponent->StateAnimStart(0x12, 1.0f, 400);

    float angle = static_cast<float>(
        atan2(static_cast<double>(-direction.X), static_cast<double>(-direction.Y)) *
        57.29577951308232) + IComponent::m_gameObject->m_unk_64.Z;
    while (angle >= 180.0f)
        angle -= 360.0f;
    while (angle < -180.0f)
        angle += 360.0f;
    m_unk_68 = angle;

    glitch::core::vector2df roll(0.0f, 1.0f);
    glitch::core::vector2df center(0.0f, 0.0f);
    roll.rotateBy(angle, center);
    roll.normalize();
    UpdateRollIntensity(roll);
    PlayJumpStartSound();
}

void RemotePlayerComponent::PlayJumpStartSound()
{
    int material = IComponent::m_gameObject->m_unk_44;
    for (int index = 0; index < 19; ++index) {
        MaterialJumpEvent &event = g_00559d20[index];
        if (event.m_material != material)
            continue;

        char sound[64];
        snprintf(sound, sizeof(sound), "%s_mp", event.m_sound);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play(
            sound, IComponent::m_gameObject->m_unk_58, 0, false);
    }
}

void RemotePlayerComponent::ReloadWeapon()
{
    m_unk_6D = true;
    m_playerAnimationComponent->TorsoAnimStart(
        g_0051498c[m_weaponComponent->m_componentWeapon->m_unk_8].m_animationName,
        false, 1.0f, 300);
    float duration = m_playerAnimationComponent->GetReloadingAnimDuration();

    if (!CBulletTime::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
               "../../src/Game/Gameplay/BulletTime.h");
    int durationMs = CBulletTime::Singleton->IsActive()
        ? m_weaponComponent->m_componentWeapon->m_unk_24
        : m_weaponComponent->m_componentWeapon->m_unk_20;
    m_playerAnimationComponent->SetReloadingAnimScale(duration / static_cast<float>(durationMs));

    if (m_weaponComponent) {
        m_weaponComponent->PlayReloadSound();
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }
}

void RemotePlayerComponent::UpdateRollIntensity(glitch::core::vector2df roll)
{
    if (roll.X != 0.0f || __builtin_isnan(roll.X) ||
        roll.Y != 0.0f || __builtin_isnan(roll.Y)) {
        float intensity = __builtin_fabsf(roll.X) + __builtin_fabsf(roll.Y);
        roll.X /= intensity;
        roll.Y /= intensity;
        m_unk_60 = roll.Y >= 0.0f ? roll.Y : 0.0f;
        m_unk_64 = roll.Y < 0.0f ? -roll.Y : 0.0f;
        m_unk_58 = roll.X < 0.0f ? -roll.X : 0.0f;
        m_unk_5C = roll.X >= 0.0f ? roll.X : 0.0f;
    } else {
        m_unk_60 = 0.0f;
        m_unk_64 = 0.0f;
        m_unk_58 = 0.0f;
        m_unk_5C = 0.0f;
    }
}

void RemotePlayerComponent::SwapWeapon(int weaponId)
{
    if (m_gameObject) {
        m_gameObject->SetVisible(false);
        if (m_weaponComponent) {
            m_weaponComponent->StopPlayingShootSound(true);
            m_weaponComponent = 0;
        }
        if (m_gameObject) {
            delete m_gameObject;
            m_gameObject = 0;
        }
    }

    m_gameObject = CLevel::GetLevel()->m_gameObjectManager->CreateObjectFromLibrary(weaponId, 0, 0);
    m_weaponComponent = static_cast<CWeaponComponent *>(m_gameObject->GetComponent(0x1e));
    if (m_weaponComponent) {
        m_weaponComponent->Init();
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }

    AttachWeaponNode();
    m_gameObject->SetVisible(true);
    if (m_weaponComponent->m_componentWeapon->m_unk_4 == 5) {
        m_gameObject->SetRotation(glitch::core::vector3df(0.0f, 0.0f, 0.0f));
    }
    m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(
        m_weaponComponent->m_componentWeapon->m_unk_8);
}
