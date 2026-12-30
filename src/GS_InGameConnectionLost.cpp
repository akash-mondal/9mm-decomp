#include "game/GS_InGameConnectionLost.h"
#include "functions.h"
#include "globals.h"

bool GS_InGameConnectionLost::isKindOf(int value)
{
    return value == 0x2e;
}

void GS_InGameConnectionLost::Pause()
{
}

void GS_InGameConnectionLost::Resume()
{
}

void GS_InGameConnectionLost::Render()
{
    GetParent(0)->Render();
}
