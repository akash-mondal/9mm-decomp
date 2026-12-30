#include "game/CAIController.h"
#include "game/CGameObject.h"
#include "game/CZone.h"
#include "functions.h"
#include "globals.h"
#include "game/CAIGroup.h"

void CAIController::RegisterLastPositionOfTarget(const glitch::core::vector3df &vector3df2, CGameObject *gameObject, CZone *zone)
{
    m_unk_34.X = vector3df2.X;
    m_unk_34.Y = vector3df2.Y;
    m_unk_34.Z = vector3df2.Z;
    m_gameObject = gameObject;
    m_zone = zone;
}

CAIGroup *CAIController::CreateGroup(int value)
{
    CAIGroup *aiGroup = new CAIGroup(value);
    CAIGroup *aiGroup2 = aiGroup;
    m_unk_58.push_back(aiGroup2);
    return aiGroup2;
}
