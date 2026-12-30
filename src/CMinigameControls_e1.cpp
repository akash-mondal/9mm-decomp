#include "game/CMinigameControls.h"
#include "functions.h"
#include "globals.h"

void CMinigameControls::setProgress(int value, int value2)
{
    m_unk_DC = value;
    m_unk_E0 = value2;
}

bool CMinigameControls::started()
{
    return m_unk_14;
}
