#include "game/RemotePlayerComponent.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CWeaponComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/scene/ISceneNode.h"
#include <stdio.h>

int S_GetTime();
int random(int, int);
const char **GetFootstepSoundEvent(int, bool);

struct MaterialSound {
    int material;
    const char *footstep;
    const char *roll;
};

extern MaterialSound g_00559d20[19];

template <>
std::_Deque_base<std::pair<float, int>, std::allocator<std::pair<float, int> > >
::_Deque_base(const std::allocator<std::pair<float, int> > &, size_t)
    __attribute__((noinline));

template <>
std::_Deque_base<std::pair<glitch::core::vector3df, int>, std::allocator<std::pair<glitch::core::vector3df, int> > >
::_Deque_base(const std::allocator<std::pair<glitch::core::vector3df, int> > &, size_t)
    __attribute__((noinline));

void RemotePlayerComponent::UpdateMoveIntensity(glitch::core::vector2df move)
{
    if (move.X != 0.0f || move.Y != 0.0f) {
        float intensity = __builtin_fabsf(move.X) + __builtin_fabsf(move.Y);
        move.X /= intensity;
        move.Y /= intensity;

        if (move.Y >= 0.0f) {
            m_unk_50 = move.Y;
            m_unk_54 = 0.0f;
            m_unk_40 = move.X < 0.0f ? -move.X : 0.0f;
            m_unk_44 = move.X >= 0.0f ? move.X : 0.0f;
            m_unk_48 = 0.0f;
            m_unk_4C = 0.0f;
        } else {
            m_unk_50 = 0.0f;
            m_unk_54 = -move.Y;
            m_unk_40 = 0.0f;
            m_unk_44 = 0.0f;
            m_unk_48 = move.X < 0.0f ? -move.X : 0.0f;
            m_unk_4C = move.X >= 0.0f ? move.X : 0.0f;
        }
    } else {
        m_unk_50 = 0.0f;
        m_unk_54 = 0.0f;
        m_unk_40 = 0.0f;
        m_unk_44 = 0.0f;
        m_unk_48 = 0.0f;
        m_unk_4C = 0.0f;
    }

    m_unk_3C = 1;
}

bool RemotePlayerComponent::MoveTo(const glitch::core::vector3df &position)
{
    glitch::core::vector3df delta(
        position.X - IComponent::m_gameObject->m_unk_58.X,
        position.Y - IComponent::m_gameObject->m_unk_58.Y,
        position.Z - IComponent::m_gameObject->m_unk_58.Z);
    m_unk_AC.smooth(delta, S_GetTime(), 0.9f, 250);

    glitch::core::vector2df direction(m_unk_AC.m_value.X, m_unk_AC.m_value.Y);
    glitch::core::vector2df center(0.0f, 0.0f);
    direction.rotateBy(-IComponent::m_gameObject->m_unk_64.Z, center);
    direction.normalize();

    if (__builtin_fabsf(direction.Y) < 0.2f) {
        direction.Y = m_unk_E0 * __builtin_fabsf(direction.Y);
    } else {
        m_unk_E0 = direction.Y > 0.0f ? 1.0f : -1.0f;
    }

    UpdateMoveIntensity(direction);
    IComponent::m_gameObject->SetPosition(position);
    return true;
}

RemotePlayerComponent::RemotePlayerComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_unk_14(0)
    , m_gameObject(NULL)
    , m_weaponComponent(NULL)
    , m_unk_24(NULL)
    , m_unk_28(NULL)
    , m_playerAnimationComponent(NULL)
    , m_unk_30(0)
    , m_unk_34(0)
    , m_unk_38(0)
    , m_unk_3C(0)
    , m_unk_40(0.0f)
    , m_unk_44(0.0f)
    , m_unk_48(0.0f)
    , m_unk_4C(0.0f)
    , m_unk_50(0.0f)
    , m_unk_54(0.0f)
    , m_unk_58(0.0f)
    , m_unk_5C(0.0f)
    , m_unk_60(0.0f)
    , m_unk_64(0.0f)
    , m_unk_68(0.0f)
    , m_unk_6D(false)
    , m_unk_6E(false)
    , m_unk_6F(false)
    , m_unk_70(false)
    , m_unk_71(false)
    , m_unk_72(false)
    , m_unk_73(false)
    , m_unk_74(false)
    , m_unk_75(false)
    , m_unk_78(0)
    , m_unk_AC()
    , m_unk_E0(1.0f)
{
    m_unk_AC.m_value.X = 0.0f;
    m_unk_AC.m_value.Y = 0.0f;
    m_unk_AC.m_value.Z = 0.0f;

    IComponent::m_gameObject->m_componentListenerArray.AddComponent(this);
    IComponent::m_gameObject->m_healthComponent->m_unk_38.AddComponent(this);
    ReInit();
}

void RemotePlayerComponent::Init()
{
    SpawnPlayer();

    m_playerAnimationComponent = IComponent::m_gameObject->m_playerAnimationComponent;
    m_playerAnimationComponent->m_unk_108.AddComponent(this);
    m_playerAnimationComponent->SetMoveIntensities(
        &m_unk_40, &m_unk_44, &m_unk_48, &m_unk_4C, &m_unk_50, &m_unk_54);
    m_playerAnimationComponent->SetRollIntensities(
        &m_unk_58, &m_unk_5C, &m_unk_60, &m_unk_64);
    m_playerAnimationComponent->SetupCustomEvents();

    m_unk_24 = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop1-node");
    m_unk_28 = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop2-node");

    if (m_unk_24)
        m_unk_24->getParent()->getUID();

    if (!m_gameObject) {
        m_gameObject = CLevel::GetLevel()->m_gameObjectManager->CreateObjectFromLibrary(
            0x235d, NULL, NULL);
        m_gameObject->SetVisible(true);
        m_weaponComponent = static_cast<CWeaponComponent *>(m_gameObject->GetComponent(0x1e));
        if (m_weaponComponent) {
            m_weaponComponent->Init();
            m_weaponComponent->m_gameObject = IComponent::m_gameObject;
            m_weaponComponent->StopPlayingShootSound(true);
        }
        AttachWeaponNode();
    }

    m_unk_78 = random(20000, 30000);
}

int RemotePlayerComponent::PlayBodyRollSound()
{
    glitch::core::vector3df start = IComponent::m_gameObject->m_unk_58;
    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    triangle.pointA = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    triangle.pointB = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    triangle.pointC = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df end(start.X + 0.0f, start.Y + 0.0f, start.Z - 50.0f);
    ECollisionTypes material;
    CZone *zone = IComponent::m_gameObject->m_unk_CC;
    CLevel::GetLevel()->CollisionCheck(start, zone, end, hit, triangle, material, true);
    IComponent::m_gameObject->m_unk_44 = material;

    for (int index = 0; index < 19; ++index) {
        if (g_00559d20[index].material != material)
            continue;

        char sound[64];
        snprintf(sound, sizeof(sound), "%s_mp", g_00559d20[index].roll);
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play(sound, start, 0, false);
    }

    return 0;
}

int RemotePlayerComponent::PlayFootstepSound()
{
    glitch::core::vector3df start = IComponent::m_gameObject->m_unk_58;
    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    triangle.pointA = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    triangle.pointB = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    triangle.pointC = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df end(start.X + 0.0f, start.Y + 0.0f, start.Z - 40.0f);
    ECollisionTypes material;
    CZone *zone = IComponent::m_gameObject->m_unk_CC;
    CLevel::GetLevel()->CollisionCheck(start, zone, end, hit, triangle, material, true);
    IComponent::m_gameObject->m_unk_44 = material;

    char sound[64];
    snprintf(sound, sizeof(sound), "%s_mp",
             *GetFootstepSoundEvent(material, m_unk_73));
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->PlayEvent(sound, start, 0);

    return 0;
}
