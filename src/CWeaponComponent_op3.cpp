#include "game/CWeaponComponent.h"
#include "game/CGameObject.h"
#include "game/VoxSoundManager.h"
#include "glitch/scene/ISceneNode.h"
#include <cstdio>

// m_unk_44 holds the time left until each ejected shell hits the ground, oldest first.
void CWeaponComponent::Update(int deltaTime)
{
    if (!OwnerIsRemotePlayer()) {
        for (unsigned int i = 0; i != m_unk_44.size(); ++i)
            m_unk_44[i] -= deltaTime;

        if (!m_unk_44.empty() && m_unk_44[0] < 0) {
            const glitch::core::vector3df position = m_gameObject->GetSceneNode()->getAbsolutePosition();
            if (VoxSoundManager::Singleton == NULL)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->PlayEvent("env_bullet_shells", position, 0);
            m_unk_44.pop_front();
        }
    }

    m_unk_74 += deltaTime;
    if (m_unk_78)
        StopPlayingShootSound(false);
}
