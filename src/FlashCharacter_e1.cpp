#include "game/FlashCharacter.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/edit_text_character.h"

bool FlashCharacter::initialized() const
{
    return m_myMenuFX != 0;
}

void FlashCharacter::invalidate()
{
    m_edit_text_character = 0;
}

void FlashCharacter::SetEnabled(bool value)
{
    if (validate()) {
        m_myMenuFX->SetEnabled(m_edit_text_character, value);
    }
}

void FlashCharacter::SetColorTransform(unsigned int value, unsigned int value2)
{
    if (validate()) {
        m_myMenuFX->SetColorTransform(m_edit_text_character, value, value2);
    }
}

void FlashCharacter::GotoFrame(int value, bool enabled)
{
    if (validate()) {
        m_myMenuFX->GotoFrame(m_edit_text_character, value, enabled);
    }
}

void FlashCharacter::GotoFrame(const char *text, bool enabled)
{
    if (validate()) {
        m_myMenuFX->GotoFrame(m_edit_text_character, text, enabled);
    }
}

void FlashCharacter::SetPosition(int value, int value2)
{
    if (validate()) {
        m_myMenuFX->SetPosition(m_edit_text_character, static_cast<int>(static_cast<float>(value) * m_flashManager->m_unk_B4), static_cast<int>(static_cast<float>(value2) * m_flashManager->m_unk_B8));
    }
}

bool FlashCharacter::GetBounds(glitch::core::recti &recti2) const
{
    if (!validate()) {
        return 0;
    }
    m_myMenuFX->GetBounds(recti2, m_edit_text_character);
    recti2.m_unk_0 = static_cast<int>(static_cast<float>(recti2.m_unk_0) / m_flashManager->m_unk_B4);
    recti2.m_unk_4 = static_cast<int>(static_cast<float>(recti2.m_unk_4) / m_flashManager->m_unk_B8);
    recti2.m_unk_8 = static_cast<int>(static_cast<float>(recti2.m_unk_8) / m_flashManager->m_unk_B4);
    recti2.m_unk_C = static_cast<int>(static_cast<float>(recti2.m_unk_C) / m_flashManager->m_unk_B8);
    return 1;
}

int FlashCharacter::GetTextWidth() const
{
    gameswf::edit_text_character *a_edit_text_character;
    if (validate() && (a_edit_text_character = m_edit_text_character, a_edit_text_character->is(0x20))) {
        return static_cast<int>((m_edit_text_character->m_rect.m_unk_4 - m_edit_text_character->m_rect.m_unk_0) / 2e+01f) / 2;
    }
    return 0;
}

bool FlashCharacter::IsPlaying()
{
    if (!validate()) {
        return 0;
    }
    gameswf::edit_text_character *a_edit_text_character = m_edit_text_character;
    return a_edit_text_character->get_play_state() != 1;
}
