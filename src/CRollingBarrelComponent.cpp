#include "game/CRollingBarrelComponent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CRollingBarrelComponent::SaveLoad(CMemoryStream *memoryStream)
{
    SetState(memoryStream->ReadInt());
}
