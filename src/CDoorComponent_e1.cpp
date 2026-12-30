#include "game/CDoorComponent.h"
#include "functions.h"
#include "globals.h"

void CDoorComponent::ReInit()
{
}

void CDoorComponent::ResetComponent()
{
    m_isEnabled = 1;
    m_isOpened = 0;
    m_isLocked = 0;
}

bool CDoorComponent::IsAutoClosed()
{
    return m_isAutoClosed;
}

bool CDoorComponent::IsLocked()
{
    return m_isLocked;
}

void CDoorComponent::SetLocked(bool value)
{
    m_isLocked = value;
}

bool CDoorComponent::IsEnabled()
{
    return m_isEnabled;
}
