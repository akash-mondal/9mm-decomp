#include "game/FlashEventableObject.h"

bool FlashEventableObject::IsFlashButtonInstance() const
{
    return false;
}

void FlashEventableObject::SetState(int state)
{
    switch (m_unk_8) {
    case 1:
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        m_unk_4 = E_STATE_4;
        return;
    default:
        break;
    }

    const eState previousState = m_unk_4;
    if (state == previousState)
        return;

    m_unk_4 = static_cast<eState>(state);
    OnStateChange(previousState);
}

void FlashEventableObject::ResetState()
{
    OnStateChange(m_unk_4);
}

void FlashEventableObject::OnStateChange(eState)
{
}

void FlashEventableObject::SetEnable(bool enabled)
{
    if (m_unk_4 == E_STATE_4)
        return;

    if (enabled)
        SetState(E_STATE_0);
    else
        SetState(E_STATE_1);
}

void FlashEventableObject::SetVisible(bool visible)
{
    if (visible)
        SetState(E_STATE_0);
    else
        SetState(E_STATE_4);
}
