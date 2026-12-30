#include "game/CMotionComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"

int CMotionComponent::GetType() const
{
    return 0x13;
}

void CMotionComponent::ReleaseTarget()
{
    m_gameObject = 0;
    m_unk_11C = 0;
}

void CMotionComponent::LockTarget(CGameObject *gameObject)
{
    m_gameObject = gameObject;
    m_unk_11C = 1;
}
