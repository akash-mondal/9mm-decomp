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
    recti2.UpperLeftCorner.X = static_cast<int>(static_cast<float>(recti2.UpperLeftCorner.X) / m_flashManager->m_unk_B4);
    recti2.UpperLeftCorner.Y = static_cast<int>(static_cast<float>(recti2.UpperLeftCorner.Y) / m_flashManager->m_unk_B8);
    recti2.LowerRightCorner.X = static_cast<int>(static_cast<float>(recti2.LowerRightCorner.X) / m_flashManager->m_unk_B4);
    recti2.LowerRightCorner.Y = static_cast<int>(static_cast<float>(recti2.LowerRightCorner.Y) / m_flashManager->m_unk_B8);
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

template<> void gameswf::weak_ptr<gameswf::character>::check_proxy() const;

bool FlashCharacter::validate() const {
    if (!m_myMenuFX)
        return false;
    gameswf::edit_text_character *etc = m_edit_text_character;
    if (!etc || (etc->m_unk_94 == 0 && (etc->m_smart_ptr_proxy.check_proxy(), etc->m_smart_ptr_proxy.m_player != NULL || etc->m_unk_38 != -1)) || static_cast<gameswf::character *>(m_edit_text_character)->m_tu_string->c_str() == 0 || static_cast<gameswf::character *>(m_edit_text_character)->m_tu_string->size() != size() || strcmp(static_cast<gameswf::character *>(m_edit_text_character)->m_tu_string->c_str(), c_str()) != 0) {
        const_cast<FlashCharacter *>(this)->m_edit_text_character = static_cast<gameswf::edit_text_character *>(m_myMenuFX->Find(c_str()));
    }
    return m_edit_text_character != 0;
}
