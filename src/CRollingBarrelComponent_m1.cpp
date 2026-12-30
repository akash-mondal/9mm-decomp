#include "game/CRollingBarrelComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CComponentRollingBarrel.h"
#include "game/CDamage.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CLevel.h"
#include "game/C9mmSceneManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include <cmath>
#include <cstdio>

extern C9mmSceneManager **g_005146b0;

static inline long long PackSoundHandle(int low, int high)
{
    return static_cast<long long>(
        (static_cast<unsigned long long>(static_cast<unsigned int>(high)) << 32) |
        static_cast<unsigned int>(low));
}

void CRollingBarrelComponent::SetState(int state)
{
    m_unk_14 = state;
    m_unk_18 = 0;

    switch (state) {
    case 0:
        m_gameObject->GetSceneNode()->setVisible(true);
        m_gameObject->m_animationComponent->PlayAnimation(
            m_componentRollingBarrel->m_unk_8.c_str(), 0);

        if (m_gameObject->m_animationComponent->m_unk_14 == 0)
            return;
        m_gameObject->m_animationComponent->m_unk_34 = false;
        if (m_gameObject->m_animationComponent->m_unk_14 == 0)
            return;

        {
            CAnimationComponent *animation = m_gameObject->m_animationComponent;
            float oldSpeed = animation->m_unk_30;
            animation->m_unk_30 = 0.0f;
            if (oldSpeed < 0.0f)
                animation->m_unk_3C = animation->m_unk_24 - 1 - animation->m_unk_3C;
        }
        return;

    case 1:
        m_gameObject->GetSceneNode()->setVisible(true);
        m_gameObject->m_animationComponent->PlayAnimation(
            m_componentRollingBarrel->m_unk_8.c_str(), 0);

        if (m_gameObject->m_animationComponent->m_unk_14 == 0)
            return;
        m_gameObject->m_animationComponent->m_unk_34 = false;
        if (m_gameObject->m_animationComponent->m_unk_14 == 0)
            return;

        {
            CAnimationComponent *animation = m_gameObject->m_animationComponent;
            float oldSpeed = animation->m_unk_30;
            animation->m_unk_30 = 1.0f;
            if (oldSpeed < 0.0f)
                animation->m_unk_3C = animation->m_unk_24 - 1 - animation->m_unk_3C;
        }
        return;

    case 2: {
        m_gameObject->GetSceneNode()->setVisible(false);

        glitch::core::vector3df soundPosition = m_sceneNode->getAbsolutePosition();
        if (VoxSoundManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->PlayEvent("env_grenade_explosion", soundPosition, 0);

        long long handle = PackSoundHandle(m_unk_28, m_unk_2C);
        if (VoxSoundManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->StopByHandleId(
            "sfx_metallic_barrel_roll_start_loop", handle, 0);

        glitch::core::vector3df barrelPosition = m_sceneNode->getAbsolutePosition();
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        float offsetX = player->m_unk_58.X - barrelPosition.X;
        float offsetY = player->m_unk_58.Y - barrelPosition.Y;
        float offsetZ = player->m_unk_58.Z - barrelPosition.Z;
        float distance = __builtin_sqrtf(
            offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);

        if (distance < m_componentRollingBarrel->m_unk_18) {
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
        if (VoxSoundManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->StopByHandleId(
            "sfx_metallic_barrel_roll_start_loop", handle, 0);
        return;
    }

    default:
        return;
    }
}
