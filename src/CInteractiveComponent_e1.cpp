#include "game/CInteractiveComponent.h"
#include "game/CComponentListenerArray.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

void CInteractiveComponent::Init()
{
    reinterpret_cast<CComponentListenerArray *>(reinterpret_cast<int>(m_gameObject) + 0x140)->AddComponent(this);
}

void CInteractiveComponent::SetState(CInteractiveComponent::EInteractiveIconState value)
{
    m_state = value;
}

int CInteractiveComponent::GetType() const
{
    return 0x2a;
}

void CInteractiveComponent::ResetComponent()
{
    m_unk_D = 1;
    m_state = 0;
}

void CInteractiveComponent::ReInit()
{
}

void CInteractiveComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->WriteBool(m_unk_D);
    memoryStream->WriteInt(m_state);
}
