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

void FlashManager::GotoFrame(const char *text, int value, bool enabled) const
{
    m_myMenuFX->GotoFrame(text, value, enabled);
}

void FlashManager::SetTextScaled(const char *text, const char *text2, bool enabled, float value) const
{
    m_myMenuFX->SetText(text, text2, enabled, value);
}

void FlashManager::SetText(const char *text, const char *text2, bool enabled, bool enabled2) const
{
    if (enabled2) {
        float amount = GetCurrSizeReduction();
        m_myMenuFX->SetText(text, text2, enabled, amount);
        return;
    }
    m_myMenuFX->SetText(text, text2, enabled);
}
