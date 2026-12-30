#include "game/CDestroyableComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CComponentDestroyable.h"
#include "game/CDamage.h"
#include "game/CDecalComponent.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CContainerDestroySound.h"
#include "game/CContainerHitProperty.h"
#include "game/CItemsDroppableComponent.h"
#include "game/CLevel.h"
#include "game/CZone.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

CDestroyableComponent::CDestroyableComponent(CGameObject *gameObject)
    : IComponent()
{
    m_gameObject = gameObject;
    m_unk_8 = NULL;
    m_unk_C = 0;
    m_unk_D = true;
    m_unk_20 = NULL;
    m_unk_38 = NULL;
    m_unk_48 = NULL;
    m_unk_58 = -1;
    m_unk_5C = -1;
    m_unk_60 = NULL;
    m_unk_64 = NULL;
    m_unk_68 = 0;
    m_unk_6C = 0;
}

void CDestroyableComponent::ReInit()
{
    Init();
}

void CDestroyableComponent::ResetComponent()
{
    Init();
}

bool CDestroyableComponent::IsDestroyed()
{
    return m_componentDestroyable->m_unk_4 <= 0;
}

void CDestroyableComponent::DamageSingleObject(CGameObject *target) const
{
    CGameObject *object = m_gameObject;
    if (object == target)
        return;

    float offsetX = object->m_unk_58.X - target->m_unk_58.X;
    float offsetY = object->m_unk_58.Y - target->m_unk_58.Y;
    float offsetZ = object->m_unk_58.Z - target->m_unk_58.Z;
    float distance = __builtin_sqrtf(offsetX * offsetX +
                                     offsetY * offsetY +
                                     offsetZ * offsetZ);

    float damageRange = static_cast<float>(m_componentDestroyable->m_unk_50);
    if (distance > damageRange)
        return;

    float damageAmount = m_componentDestroyable->m_unk_58;
    if (damageRange == 0.0f)
        damageAmount =
            (m_componentDestroyable->m_unk_54 + damageAmount) * 0.5f;
    else
        damageAmount =
            (distance / damageRange) *
                (m_componentDestroyable->m_unk_54 - damageAmount) +
            damageAmount;

    CDamage damage;
    damage.m_unk_0 = damageAmount;
    damage.m_unk_4 = 0;
    damage.m_unk_8 = -1;
    damage.m_unk_C = 0;
    damage.m_unk_10 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    damage.m_unk_1C = 0;
    damage.m_unk_20 = -1;
    damage.m_unk_24 = 1;
    damage.m_gameObject = NULL;
    damage.m_unk_2C = false;
    damage.m_unk_2D = false;
    damage.m_unk_2E = !m_componentDestroyable->m_unk_5D;
    target->ReceiveDamage(damage);
}

void CDestroyableComponent::DamageAllObjects() const
{
    if (static_cast<float>(m_componentDestroyable->m_unk_50) < 0.01f ||
        m_componentDestroyable->m_unk_58 < 0.01f)
        return;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    if (m_componentDestroyable->m_unk_5C)
        DamageSingleObject(player);

    std::vector<CGameObject *> &objects =
        m_gameObject->m_unk_CC->m_unk_54;
    for (std::vector<CGameObject *>::iterator it = objects.begin();
         it != objects.end(); ++it) {
        if (*it != player)
            DamageSingleObject(*it);
    }
}

void CDestroyableComponent::DropDecal() const
{
    int decalId = m_componentDestroyable->m_unk_4C;
    if (decalId <= 0)
        return;

    CGameObject *object = CLevel::GetLevel()->FindObjectInRoom(
        decalId, m_gameObject->m_unk_CC);
    if (object == NULL)
        return;

    CDecalComponent *decal =
        static_cast<CDecalComponent *>(object->GetComponent(0x1f));
    if (decal != NULL)
        decal->Activate();
}

void CDestroyableComponent::PlayDieEffect()
{
    int effectId = m_componentDestroyable->m_unk_34;
    if (effectId <= 0)
        return;

    CGameObject *object =
        CLevel::GetLevel()->GetElementById(effectId, true, false);
    if (object == NULL)
        return;

    if (m_unk_64 != NULL)
        m_unk_64->addChild(object->GetSceneNode());
    else
        m_gameObject->GetSceneNode()->addChild(object->GetSceneNode());

    CEffectComponent *effect =
        static_cast<CEffectComponent *>(object->GetComponent(0x47));
    effect->SetVisible(true);
    effect->Restart(false);
}

void CDestroyableComponent::PlayHitEffect()
{
    int effectId = m_componentDestroyable->m_unk_2C;
    if (effectId <= 0)
        return;

    CGameObject *object =
        CLevel::GetLevel()->GetElementById(effectId, true, false);
    if (object == NULL)
        return;

    if (m_unk_60 != NULL)
        m_unk_60->addChild(object->GetSceneNode());
    else
        m_gameObject->GetSceneNode()->addChild(object->GetSceneNode());

    CEffectComponent *effect =
        static_cast<CEffectComponent *>(object->GetComponent(0x47));
    effect->SetVisible(true);
    effect->Restart(false);
}

void CDestroyableComponent::PlayHitAnimation()
{
    CAnimationComponent *animation = m_gameObject->m_animationComponent;
    animation->PlayAnimation(*m_unk_38, 0);

    animation = m_gameObject->m_animationComponent;
    if (animation->m_unk_14 != 0)
        animation->m_unk_34 = false;

    ++m_unk_38;
    if (m_unk_38 == &m_unk_2C[0] + m_unk_2C.size())
        m_unk_38 = &m_unk_2C[0];
}

void CDestroyableComponent::PlayHitSound()
{
    if (m_unk_48 == &m_unk_3C[0] + m_unk_3C.size())
        return;

    glitch::core::vector3df position =
        m_gameObject->GetSceneNode()->getAbsolutePosition();
    const char *sound = *m_unk_48;

    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(sound, position, 0, false);

    ++m_unk_48;
    if (m_unk_48 == &m_unk_3C[0] + m_unk_3C.size())
        m_unk_48 = &m_unk_3C[0];
}

void CDestroyableComponent::DropAnyItems()
{
    CItemsDroppableComponent *droppable =
        static_cast<CItemsDroppableComponent *>(
            m_gameObject->GetComponent(0x37));
    if (droppable != NULL)
        droppable->DropItems();
}

void CDestroyableComponent::InitSounds()
{
    m_unk_3C.clear();
    for (unsigned int i = 0; i < m_componentDestroyable->m_unk_20.size();
         ++i) {
        const glitch::core::stringc &sound =
            m_componentDestroyable->m_unk_20[i].m_unk_8;
        if (!sound.empty())
            m_unk_3C.push_back(sound.c_str());
    }
    m_unk_48 = &m_unk_3C[0];

    for (unsigned int i = 0; i < m_componentDestroyable->m_unk_3C.size();
         ++i) {
        const glitch::core::stringc &sound =
            m_componentDestroyable->m_unk_3C[i].m_unk_0;
        if (!sound.empty())
            m_unk_4C.push_back(sound.c_str());
    }
}
