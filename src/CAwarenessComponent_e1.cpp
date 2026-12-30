#include "game/CAwarenessComponent.h"
#include "functions.h"
#include "globals.h"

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
