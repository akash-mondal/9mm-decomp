#include "game/CComponentJump.h"
#include "game/CContainerJump.h"
#include "game/CMemoryStream.h"
#include "game/CJumpComponent.h"
#include "game/CGameObject.h"

DEFINED_IN_HEADER(CComponentJump::~CComponentJump() {})

void CJumpComponent::Init()
{
    m_unk_4C = 0.01f;
    m_unk_58 = 0.5f;
    m_unk_50 = -1.0f;
    m_unk_10 = 0;
}

void CJumpComponent::GetNextPoint(glitch::core::vector3df &point, float t)
{
    const float t2 = t * t;
    const float t3 = t * t2;
    const float startWeight = 2.0f * t3 - 3.0f * t2 + 1.0f;
    const float endWeight = -2.0f * t3 + 3.0f * t2;
    const float startTangentWeight = t3 - 2.0f * t2 + t;
    const float endTangentWeight = t3 - t2;

    point = m_unk_90 * startWeight + m_unk_9C * endWeight + m_unk_78 * startTangentWeight + m_unk_84 * endTangentWeight;
}

void CJumpComponent::OnEvent(int value, const void *data)
{
}

CJumpComponent::~CJumpComponent()
{
    if (m_componentJump && m_componentJump != m_unk_8)
        delete m_componentJump;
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

            m_componentListenerArray.Notify(12, NULL);
            return;
        }

        m_unk_B4 = m_unk_C0;
        GetNextPoint(m_unk_C0, m_unk_50);

        m_unk_A8 = m_unk_C0 - m_unk_B4;
        m_unk_64 = remainingDistance - segmentLength;
        m_unk_68 = m_unk_A8.getLength();
        m_unk_A8.normalize();
    }

    m_gameObject->SetPosition(m_unk_B4 + m_unk_A8 * m_unk_64);
}

CJumpComponent::CJumpComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}

void CJumpComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentJump = new CComponentJump();
        m_componentJump->Load(stream);
    } else {
        m_componentJump = static_cast<CComponentJump *>(m_unk_8);
    }
}

int CJumpComponent::GetType() const
{
    return 0x18;
}

void CContainerJump::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
}

void CComponentJump::Load(CMemoryStream *stream)
{
    const int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerJump());
        m_unk_4.back().Load(stream);
    }
}
