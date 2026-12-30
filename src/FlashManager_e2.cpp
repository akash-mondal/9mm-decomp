#include "game/FlashManager.h"
#include "game/RenderFX.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "game/MenuFX.h"
#include "game/MenuState.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/root.h"
#include "gameswf/edit_text_character.h"

void FlashManager::SetText(const char *text, const char *text2, bool enabled) const
{
    m_myMenuFX->SetText(text, text2, enabled);
}

MenuState *FlashManager::GetHud()
{
    MenuFX *menuFX = m_myMenuFX;
    return menuFX->GetState("Hud");
}

gameswf::array<gameswf::character *> *FlashManager::FindCharacters(gameswf::character *a_character, const char *text, int value) const
{
    RenderFX *renderFX = m_myMenuFX;
    return renderFX->FindCharacters(a_character, text, value);
}

void FlashManager::SetAlpha(const char *text, float value)
{
    m_myMenuFX->SetAlpha(text, value);
}

gameswf::edit_text_character *FlashManager::FindEditTextChar(const char *text)
{
    RenderFX *renderFX = m_myMenuFX;
    return renderFX->Find(text);
}

gameswf::character *FlashManager::FindElement(const char *text) const
{
    RenderFX *renderFX = m_myMenuFX;
    return renderFX->Find(text);
}

gameswf::root *FlashManager::GetFlashRoot() const
{
    RenderFX *renderFX = m_myMenuFX;
    return renderFX->GetRoot();
}

int FlashManager::GetTextHeight(const char *text) const
{
    RenderFX *renderFX = m_myMenuFX;
    return static_cast<int>(renderFX->GetTextHeight(text)) / 2;
}

int FlashManager::GetTextWidth(const char *text) const
{
    RenderFX *renderFX = m_myMenuFX;
    return static_cast<int>(renderFX->GetTextWidth(text)) / 2;
}

void FlashManager::SetPosition(const char *text, int value, int value2) const
{
    m_myMenuFX->SetPosition(text, static_cast<int>(static_cast<float>(value) * m_unk_B4), static_cast<int>(static_cast<float>(value2) * m_unk_B8));
}

bool FlashManager::GetLetterSpacing(const char *text, float &value) const
{
    return m_letterSpacingData.GetLetterSpacing(text, value);
}

bool FlashManager::GetBounds(glitch::core::recti &recti2, const char *text) const
{
    bool ok = m_myMenuFX->GetBounds(recti2, text);
    recti2.m_unk_0 = static_cast<int>(static_cast<float>(recti2.m_unk_0) / m_unk_B4);
    recti2.m_unk_4 = static_cast<int>(static_cast<float>(recti2.m_unk_4) / m_unk_B8);
    recti2.m_unk_8 = static_cast<int>(static_cast<float>(recti2.m_unk_8) / m_unk_B4);
    recti2.m_unk_C = static_cast<int>(static_cast<float>(recti2.m_unk_C) / m_unk_B8);
    return ok;
}
