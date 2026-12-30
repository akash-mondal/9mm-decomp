#include "game/CEffectComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

int CEffectComponent::GetType() const
{
    return 0x47;
}

void CEffectComponent::SaveLoad(CMemoryStream *memoryStream)
{
    bool ok;
    memoryStream->Read(*&ok);
    if (ok) {
        SetVisible(1);
        Restart(0);
    } else {
        SetVisible(0);
    }
}
