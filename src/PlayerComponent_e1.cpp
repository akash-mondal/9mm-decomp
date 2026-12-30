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

void PlayerComponent::ResetAiming()
{
    m_unk_25C = 0;
}

void PlayerComponent::CheckObjectsCollision(const glitch::core::vector3df &vector3df2)
{
}

float PlayerComponent::GetAimPitch() const
{
    return m_aimPitch;
}

int PlayerComponent::GetType() const
{
    return 0x21;
}

void PlayerComponent::UpdateTimers(int value)
{
    m_unk_2FC = m_unk_2FC - value;
    if (m_unk_1EC >= 1) {
        m_unk_1EC = m_unk_1EC - value;
    }
    if (m_unk_23C >= 1) {
        m_unk_23C = m_unk_23C - value;
    }
    if (m_unk_240 >= 1) {
        m_unk_240 = m_unk_240 - value;
    }
    if (m_unk_244 >= 1) {
        m_unk_244 = m_unk_244 - value;
    }
    if (m_unk_248 >= 1) {
        m_unk_248 = m_unk_248 - value;
    }
    if (m_unk_24C >= 1) {
        m_unk_24C = m_unk_24C - value;
    }
    if (m_unk_250 >= 1) {
        m_unk_250 = m_unk_250 - value;
    }
    if (m_unk_258 >= 1) {
        m_unk_258 = m_unk_258 - value;
    }
    if (m_unk_25C >= 1) {
        m_unk_25C = m_unk_25C - value;
    }
}
