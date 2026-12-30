#include "game/CSoldierAIComponent.h"
#include "game/CStateAutomatComponent.h"
#include "game/StateAutomat.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "glitch/core/vector3d.h"
#include "game/CMemoryStream.h"
#include "Structs/GameObjectState.h"
#include "game/CEffectComponent.h"
#include "game/CWeaponComponent.h"

void CSoldierAIComponent::SA_OnUpdate(StateAutomat::State &state, int value)
{
    CStateAutomatComponent::SA_OnUpdate(state, value);
}

void CSoldierAIComponent::SA_OnFocusLost(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusLost(state);
}

void CSoldierAIComponent::StopShootSound()
{
    m_weaponComponent->StopPlayingShootSound(0);
}

void CSoldierAIComponent::SA_OnFocusGain(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusGain(state);
}

Structs::GameObjectState *CSoldierAIComponent::SA_CreateStateData(int value, CMemoryStream *memoryStream)
{
    if (value != 2) {
        return CStateAutomatComponent::SA_CreateStateData(value, memoryStream);
    }
    Structs::GameObjectState *gameObjectState = new Structs::GameObjectState;
    gameObjectState->Read(memoryStream);
    return gameObjectState;
}

void CSoldierAIComponent::UpdateBleedingEffect()
{
    if (m_unk_D8 && reinterpret_cast<CGameObject *>(m_unk_5C)) {
        glitch::core::vector3d<float> a_vector3d = m_unk_5C->getAbsolutePosition();
        m_unk_D8->SetPosition(a_vector3d);
    }
}

void CSoldierAIComponent::RemoveBleedingEffect()
{
    if (!m_unk_D8) {
        return;
    }
    CEffectComponent *effectComponent = static_cast<CEffectComponent *>(m_unk_D8->GetComponent(0x47));
    effectComponent->RemoveAffector(m_fpsParticleSizeAffector);
    effectComponent->UnLoop();
    m_unk_D8->ReqInvalidate();
    m_unk_D8 = 0;
}

void CSoldierAIComponent::ResetComponent()
{
    CStateAutomatComponent::ResetComponent();
    m_unk_6C = 0;
    m_unk_6D = 0;
    m_unk_6E = 0;
    m_unk_6F = 0;
    m_unk_90 = 0;
    m_coverPoint = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_unk_A0 = 0;
    m_unk_B4 = 0;
    m_unk_40 = 0;
    m_unk_8C = 0;
    m_unk_8D = 0;
    m_unk_94 = 0;
    m_unk_95 = 0;
    m_wayPointObject = 0;
    m_unk_96 = 0;
    m_isAutomatEnabled = reinterpret_cast<bool *>(m_componentSoldierAI)[8];
    m_unk_C8 = 0;
}

void CSoldierAIComponent::ReinitWeapons()
{
    int number;
    CWeaponComponent *weaponComponent;
    if (m_unk_11C) {
        weaponComponent = static_cast<CWeaponComponent *>(m_unk_11C->GetComponent(0x1e));
        m_weaponComponent = weaponComponent;
        if (weaponComponent) {
            weaponComponent->Init();
            number = m_weaponComponent->GetClipSize();
            m_weaponComponent->SetAmmo(number);
        }
        m_unk_11C->SetVisible(0);
    }
    if (m_unk_118) {
        weaponComponent = static_cast<CWeaponComponent *>(m_unk_118->GetComponent(0x1e));
        m_weaponComponent = weaponComponent;
        if (weaponComponent) {
            weaponComponent->Init();
            number = m_weaponComponent->GetClipSize();
            m_weaponComponent->SetAmmo(number);
        }
        m_unk_118->SetVisible(1);
    }
    m_gameObject->m_npcAnimationComponent->SetMoveAnimations(m_weaponComponent->m_componentWeapon->m_unk_8);
}
