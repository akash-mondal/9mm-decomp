#include "game/FlashManager.h"
#include "game/RenderFX.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "game/MenuFX.h"
#include "game/MenuState.h"
#include "functions.h"
#include "globals.h"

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
