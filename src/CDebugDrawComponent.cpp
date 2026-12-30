#include "game/CDebugDrawComponent.h"
#include "functions.h"
#include "globals.h"

int CDebugDrawComponent::GetType() const
{
    return 0x24;
}

void CDebugDrawComponent::OnEvent(int value, const void *data)
{
}

void CDebugDrawComponent::SetMeleeCircle(float value, float value2)
{
    m_unk_68 = value;
    m_unk_70 = value2 * 0.017453292f;
}

void CDebugDrawComponent::SetVisiblityCircle(float value, float value2)
{
    m_unk_38 = value;
    m_unk_3C = value + value;
    m_unk_40 = value2 * 0.017453292f;
}
