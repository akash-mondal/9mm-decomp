#include "game/FlashManager.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/edit_text_character.h"

void FlashManager::PopAll() const
{
    GetInstance()->m_evManager->ClearAllEvents();
    m_myMenuFX->PopAll();
}

bool FlashManager::NeedSpillOutCorrection(const char *text)
{
    gameswf::edit_text_character *a_edit_text_character = GetInstance()->m_myMenuFX->Find(text);
    if (a_edit_text_character) {
        return (a_edit_text_character->m_unk_194 * 1.5f) < (a_edit_text_character->m_rect.m_unk_C - a_edit_text_character->m_rect.m_unk_8);
    }
    return 0;
}
