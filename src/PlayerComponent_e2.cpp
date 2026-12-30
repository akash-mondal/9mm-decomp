#include "game/PlayerComponent.h"
#include "functions.h"
#include "globals.h"

void PlayerComponent::SetAutoSprint(bool value)
{
    if (m_unk_3B3 && !value) {
        m_isSprinting = 0;
    }
    m_unk_3B3 = value;
}

void PlayerComponent::SetAutoRun(bool value)
{
    m_autoRun = value;
}

void PlayerComponent::RequestReloadAnimation(bool enabled)
{
    if (!m_unk_1D6) {
        m_unk_1E0 = enabled;
    }
}
