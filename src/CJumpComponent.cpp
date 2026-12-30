#include "game/CJumpComponent.h"
#include "functions.h"
#include "globals.h"

int CJumpComponent::GetType() const
{
    return 0x18;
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
