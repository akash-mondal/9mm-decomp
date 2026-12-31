#include "game/CRollingBarrelComponent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "glitch/scene/ISceneNode.h"
#include "game/CAnimationComponent.h"
#include "game/CComponentRollingBarrel.h"
#include "game/CDamage.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/C9mmSceneManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <cmath>
#include <cstdio>

extern C9mmSceneManager **g_005146b0;
int random(int, int);
static long long PackSoundHandle(int low, int high)
{
    union {
        long long value;
        unsigned int parts[2];
    } handle;
    handle.parts[0] = static_cast<unsigned int>(low);
    handle.parts[1] = static_cast<unsigned int>(high);
    return handle.value;
}

CRollingBarrelComponent::CRollingBarrelComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_sceneNode(NULL)
    , m_unk_24(-1)
    , m_unk_28(-1)
    , m_unk_2C(-1)
{
}

CRollingBarrelComponent::~CRollingBarrelComponent()
{
    if (m_componentRollingBarrel && m_componentRollingBarrel != m_unk_8)
        delete m_componentRollingBarrel;
}

void CRollingBarrelComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentRollingBarrel = new CComponentRollingBarrel();
        m_componentRollingBarrel->Load(stream);
    } else {
        m_componentRollingBarrel = static_cast<CComponentRollingBarrel *>(m_unk_8);
    }
    if (!m_componentRollingBarrel) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x45,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/RollingBarrelComponent.cpp");
    }
}

void CRollingBarrelComponent::Init()
{
    char *text = reinterpret_cast<char **>(m_componentRollingBarrel)[1];
    glitch::scene::ISceneNode *sceneNode = m_gameObject->GetSceneNode();
    m_sceneNode = sceneNode->getSceneNodeFromName(text);
    text = reinterpret_cast<char **>(m_componentRollingBarrel)[3];
    CLevel *level = CLevel::GetLevel();
    m_unk_24 = level->GetPoolIndexForEffect(text);
    SetState(0);
    m_unk_28 = -1;
    m_unk_2C = -1;
}

void CRollingBarrelComponent::SaveLoad(CMemoryStream *memoryStream)
{
    SetState(memoryStream->ReadInt());
}

void CRollingBarrelComponent::StartRolling()
{
    m_unk_1C = random(
        static_cast<int>(m_componentRollingBarrel->m_unk_10),
        static_cast<int>(m_componentRollingBarrel->m_unk_14));
    SetState(1);

    if (m_sceneNode) {
        glitch::core::vector3df pos = m_sceneNode->getAbsolutePosition();
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                "../../src/IO/Audio/VoxSoundManager.h");
        }
        *reinterpret_cast<long long *>(&m_unk_28) = VoxSoundManager::Singleton->Play(
            "sfx_metallic_barrel_roll_start_loop", pos, 0, false);
    }
}

void CRollingBarrelComponent::Update(int dt)
{
    if (m_unk_14 == 1) {
        if (m_gameObject->IsDead()) {
            SetState(2);
        } else {
            glitch::core::vector3df barrelPos = m_sceneNode->getAbsolutePosition();
            CGameObject *player = CLevel::GetLevel()->GetPlayer();
            float diffZ = barrelPos.Z - player->m_unk_58.Z;
            float diffY = barrelPos.Y - player->m_unk_58.Y;
            float diffX = barrelPos.X - player->m_unk_58.X;
            float distSq = diffX * diffX + diffY * diffY + diffZ * diffZ;
            if (distSq < static_cast<float>(m_unk_1C * m_unk_1C) ||
                m_gameObject->m_animationComponent->IsAnimationFinished()) {
                SetState(2);
            }
        }
    }
    m_unk_18 += dt;
}

void CRollingBarrelComponent::SetState(int state)
{
    m_unk_14 = state;
    m_unk_18 = 0;

    switch (state) {
    case 0: {
        m_gameObject->GetSceneNode()->setVisible(true);
        m_gameObject->m_animationComponent->PlayAnimation(
            m_componentRollingBarrel->m_unk_8.c_str(), 0);

        CAnimationComponent *animation = m_gameObject->m_animationComponent;
        if (animation->m_unk_14 == 0)
            return;
        animation->m_controllers[0].m_unk_34 = false;
        animation = m_gameObject->m_animationComponent;
        if (animation->m_unk_14 == 0)
            return;

        float oldSpeed = animation->m_controllers[0].m_unk_30;
        animation->m_controllers[0].m_unk_30 = 0.0f;
        if (!(oldSpeed < 0.0f))
            return;
        animation->m_controllers[0].m_unk_3C = animation->m_controllers[0].m_unk_24 - 1 - animation->m_controllers[0].m_unk_3C;
        return;
    }

    case 1: {
        m_gameObject->GetSceneNode()->setVisible(true);
        m_gameObject->m_animationComponent->PlayAnimation(
            m_componentRollingBarrel->m_unk_8.c_str(), 0);

        CAnimationComponent *animation = m_gameObject->m_animationComponent;
        if (animation->m_unk_14 == 0)
            return;
        animation->m_controllers[0].m_unk_34 = false;
        animation = m_gameObject->m_animationComponent;
        if (animation->m_unk_14 == 0)
            return;

        float oldSpeed = animation->m_controllers[0].m_unk_30;
        animation->m_controllers[0].m_unk_30 = 1.0f;
        if (!(oldSpeed < 0.0f))
            return;
        animation->m_controllers[0].m_unk_3C = animation->m_controllers[0].m_unk_24 - 1 - animation->m_controllers[0].m_unk_3C;
        return;
    }

    case 2: {
        m_gameObject->GetSceneNode()->setVisible(false);

        glitch::core::vector3df soundPosition = m_sceneNode->getAbsolutePosition();
        VoxSoundManager::GetInstance()->PlayEvent("env_grenade_explosion", soundPosition, 0);

        long long handle = PackSoundHandle(m_unk_28, m_unk_2C);
        VoxSoundManager::GetInstance()->StopByHandleId(
            "sfx_metallic_barrel_roll_start_loop", handle, 0);

        glitch::core::vector3df barrelPosition = m_sceneNode->getAbsolutePosition();
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        float explosionRadius = m_componentRollingBarrel->m_unk_18;
        float offsetZ = player->m_unk_58.Z - barrelPosition.Z;
        float offsetY = player->m_unk_58.Y - barrelPosition.Y;
        float offsetX = player->m_unk_58.X - barrelPosition.X;
        float distance = __builtin_sqrtf(
            offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);

        if (distance < explosionRadius) {
            CDamage damage;
            damage.m_unk_0 = m_componentRollingBarrel->m_unk_1C;
            damage.m_unk_4 = 0;
            damage.m_unk_8 = -1;
            damage.m_unk_C = 0;
            damage.m_unk_10 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
            damage.m_unk_1C = 0;
            damage.m_unk_20 = -1;
            damage.m_unk_24 = 1;
            damage.m_gameObject = 0;
            damage.m_unk_2C = false;
            damage.m_unk_2D = false;
            damage.m_unk_2E = false;
            CLevel::GetLevel()->GetPlayer()->ReceiveDamage(damage);
        }

        if (m_unk_24 < 0)
            return;

        CGameObject *effectObject =
            CLevel::GetLevel()->GetElementByIndex(m_unk_24, true, false);
        CEffectComponent *effect = static_cast<CEffectComponent *>(
            effectObject->GetComponent(0x47));
        if (effect == 0)
            return;

        (*g_005146b0)->m_globalRootSceneNode->addChild(effectObject->GetSceneNode());
        effectObject->SetPosition(barrelPosition);
        effect->SetVisible(true);
        effect->Restart(false);
        return;
    }

    case 3: {
        m_gameObject->GetSceneNode()->setVisible(false);
        long long handle = PackSoundHandle(m_unk_28, m_unk_2C);
        VoxSoundManager::GetInstance()->StopByHandleId(
            "sfx_metallic_barrel_roll_start_loop", handle, 0);
        return;
    }

    default:
        return;
    }
}

void CRollingBarrelComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->WriteInt(m_unk_14);
}

int CRollingBarrelComponent::GetType() const
{
    return 0x3d;
}
