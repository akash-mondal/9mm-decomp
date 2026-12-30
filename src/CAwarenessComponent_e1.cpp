#include "game/CAwarenessComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "game/PlayerComponent.h"

float CAwarenessComponent::GetMeleeRange()
{
    return reinterpret_cast<float *>(m_componentAwareness)[7];
}

void CAwarenessComponent::Init()
{
    ReInit();
}

void CAwarenessComponent::Update(int value)
{
    int number = m_unk_50 - 1;
    m_unk_50 = number;
    if (!number) {
        DetectTarget();
    }
}

void CAwarenessComponent::ReInit()
{
    Alert(0, 0);
}

void CAwarenessComponent::OnEvent(int value, const void *data)
{
}

int CAwarenessComponent::GetType() const
{
    return 0x15;
}

void CAwarenessComponent::ResetComponent()
{
    m_unk_7C = 0;
    m_unk_78 = 0;
    SetCurrentTarget(0);
    m_unk_5C = 0.0f;
    m_unk_50 = 1;
    m_unk_54 = 0;
}

void CAwarenessComponent::SetCurrentTarget(CGameObject *value)
{
    if (!value) {
        m_unk_55 = 0;
        m_unk_56 = 0;
        m_unk_57 = 0;
        m_unk_58 = 0;
        m_unk_59 = 0;
        m_unk_5A = 0;
    }
    PlayerComponent *playerComponent;
    CGameObject *gameObject = m_unk_78;
    if (gameObject && (value != gameObject || !m_unk_56)) {
        playerComponent = static_cast<PlayerComponent *>(gameObject->GetComponent(0x21));
        if (playerComponent) playerComponent->SetTargetedBy(m_gameObject, 0);
    }
    m_unk_78 = value;
    if (value && m_unk_56) {
        playerComponent = static_cast<PlayerComponent *>(value->GetComponent(0x21));
        if (playerComponent) playerComponent->SetTargetedBy(m_gameObject, 1);
    }
}
