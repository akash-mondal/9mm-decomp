#include "game/PlayerComponent.h"
#include "functions.h"
#include "globals.h"

float PlayerComponent::GetAimYaw() const
{
    return reinterpret_cast<float *>(m_gameObject)[0x1b] + m_aimYawOffset;
}

float PlayerComponent::GetAimYawOffset() const
{
    return m_aimYawOffset;
}

void PlayerComponent::SetAimYawOffset(float value)
{
    m_aimYawOffset = value;
}

bool PlayerComponent::IsAiming()
{
    return m_unk_25C > 0;
}

void PlayerComponent::SetAimPitch(float value)
{
    m_aimPitch = value;
}

bool PlayerComponent::IsAimingRequested()
{
    return m_unk_25C > 0;
}

void PlayerComponent::RotAimPitch(float value)
{
    m_aimPitch = m_aimPitch + value;
}
