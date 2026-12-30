#include "game/FlashManager.h"
#include "functions.h"
#include "globals.h"

void FlashManager::GotoFrame(const char *text, const char *text2, bool enabled) const
{
    m_myMenuFX->GotoFrame(text, text2, enabled);
}

void FlashManager::SetTextWithCorrection(const char *text, const char *text2, bool enabled, float value, float value2)
{
    m_myMenuFX->SetTextWithCorrection(text, text2, enabled, value, value2);
}
