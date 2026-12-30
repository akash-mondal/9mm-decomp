#include "game/CComponentJump.h"
#include "functions.h"
#include "globals.h"
#include "game/CContainerJump.h"
#include "game/CMemoryStream.h"
#include "game/CJumpComponent.h"
#include "game/CGameObject.h"

DEFINED_IN_HEADER(CComponentJump::~CComponentJump() {})

void CContainerJump::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
}

int CJumpComponent::GetType() const
{
    return 0x18;
}

void CJumpComponent::Update(int elapsedMs)
{
    if (m_unk_10 != 1)
        return;

    const float deltaTime = static_cast<float>(elapsedMs) * 0.001f;
    const float previousProgress = m_unk_5C;
    float progressDelta = deltaTime * m_unk_60;
    if (!m_unk_CC)
        progressDelta = -progressDelta;

    m_unk_5C = previousProgress + progressDelta;
    m_unk_64 += previousProgress * deltaTime;

    while (m_unk_64 > m_unk_68) {
        const float remainingDistance = m_unk_64;
        const float segmentLength = m_unk_68;

        m_unk_50 += m_unk_54;
        if (m_unk_CC && m_unk_50 >= 0.75f)
            m_unk_CC = false;

        if (m_unk_50 >= 1.0f) {
            m_unk_10 = 0;
            m_gameObject->SetPosition(m_unk_9C);

            for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
                m_componentListenerArray.pad_0[i]->OnEvent(12, 0);
            return;
        }

        m_unk_B4 = m_unk_C0;
        GetNextPoint(m_unk_C0, m_unk_50);

        m_unk_A8.X = m_unk_C0.X - m_unk_B4.X;
        m_unk_A8.Y = m_unk_C0.Y - m_unk_B4.Y;
        m_unk_A8.Z = m_unk_C0.Z - m_unk_B4.Z;

        m_unk_64 = remainingDistance - segmentLength;
        m_unk_68 = __builtin_sqrtf(m_unk_A8.X * m_unk_A8.X +
                                   m_unk_A8.Y * m_unk_A8.Y +
                                   m_unk_A8.Z * m_unk_A8.Z);
        m_unk_A8.normalize();
    }

    const glitch::core::vector3df position(
        m_unk_A8.X * m_unk_64 + m_unk_B4.X,
        m_unk_A8.Y * m_unk_64 + m_unk_B4.Y,
        m_unk_A8.Z * m_unk_64 + m_unk_B4.Z);
    m_gameObject->SetPosition(position);
}

void CJumpComponent::OnEvent(int value, const void *data)
{
}

void CJumpComponent::Init()
{
    m_unk_4C = 0.01f;
    m_unk_58 = 0.5f;
    m_unk_50 = -1.0f;
    m_unk_10 = 0;
}
