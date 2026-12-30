#include "game/CStateAutomatComponent.h"
#include "Structs/GameObjectState.h"
#include "game/CGameObject.h"
#include "game/CMotionComponent.h"
#include "game/NPCAnimationComponent.h"

void CStateAutomatComponent::SA_OnFocusGain(StateAutomat::State &state)
{
    if (!static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_1C.empty()
        && m_gameObject->m_npcAnimationComponent
        && !m_gameObject->m_motionComponent->m_unk_16C) {
        if (!m_gameObject->IsDead())
            m_gameObject->m_motionComponent->StopMotion(true);

        m_gameObject->m_npcAnimationComponent->PlayAnimation(
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_1C.c_str(),
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_28,
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_20 != 0);
        m_gameObject->m_npcAnimationComponent->SetCurrentAnimationSpeed(
            static_cast<float>(static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_24) * 0.01f);
    }

    if (static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_30 != -1) {
        SA_ProcessScriptInstruction(
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_30,
            static_cast<const Structs::GameObjectState *>(state.m_sa_State)->m_unk_2C);
    }
}

void CStateAutomatComponent::Load(CMemoryStream *)
{
}
