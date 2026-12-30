#include "game/CCivilianAIComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "game/CStateAutomatComponent.h"

int CCivilianAIComponent::GetType() const
{
    return 0x2c;
}

CCivilianAIComponent::~CCivilianAIComponent()
{
}

void CCivilianAIComponent::Init()
{
    m_gameObject->m_componentListenerArray.AddComponent(this);
}

CCivilianAIComponent::CCivilianAIComponent(CGameObject *gameObject)
    : CStateAutomatComponent(gameObject)
{
    m_componentCivilianAI = 0;
    m_unk_3C = 0;
}
