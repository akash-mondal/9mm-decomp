#include "game/CTriggerComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

int CTriggerComponent::GetType() const
{
    return 5;
}

void CTriggerComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->Write(m_unk_18);
}

void CTriggerComponent::SaveLoad(CMemoryStream *memoryStream)
{
    memoryStream->Read(m_unk_18);
}
