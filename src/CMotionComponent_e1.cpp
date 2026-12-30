#include "game/CMotionComponent.h"
#include "functions.h"
#include "globals.h"

int CMotionComponent::GetType() const
{
    return 0x13;
}

void CMotionComponent::ReleaseTarget()
{
    m_gameObject = 0;
    m_unk_11C = 0;
}
