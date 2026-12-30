#include "game/CCinematicComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CComponentListenerArray.h"

void CCinematicComponent::ResetComponent()
{
}

void CCinematicComponent::Init()
{
    CreateAnimatedObjectsArray();
    reinterpret_cast<CComponentListenerArray *>(reinterpret_cast<int>(m_gameObject->m_animationComponent) + 0x1d8)->AddComponent(this);
    reinterpret_cast<CComponentListenerArray *>(reinterpret_cast<int>(m_gameObject->m_animationComponent) + 0x170)->RemoveComponent(this);
    ReInit();
}

void CCinematicComponent::OnEvent(int value, const void *data)
{
    m_gameObject->IsVisible();
}
