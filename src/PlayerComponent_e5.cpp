#include "game/PlayerComponent.h"
#include "functions.h"
#include "globals.h"

void PlayerComponent::MeleeAttack()
{
    if (m_unk_1B8 && m_unk_180 != 1) {
        SetState(1);
    }
}
