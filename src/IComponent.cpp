#include "game/IComponent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void IComponent::SaveLoad(CMemoryStream *memoryStream)
{
    memoryStream->Read(m_unk_D);
}

void IComponent::RenderDebug()
{
}

bool IComponent::CanBeParalyzed()
{
    return 1;
}

void IComponent::ResetComponent()
{
}

void IComponent::Init()
{
}

void IComponent::Load(CMemoryStream *memoryStream)
{
}
