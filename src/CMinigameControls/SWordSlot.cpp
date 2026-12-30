#include "game/CMinigameControls.h"
#include "functions.h"
#include "globals.h"

bool CMinigameControls::SWordSlot::active(const CMinigameControls::SWordSlot &wordSlot)
{
    return wordSlot.m_unk_0 != 0;
}
