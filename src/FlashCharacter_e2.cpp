#include "game/FlashCharacter.h"
#include "functions.h"
#include "globals.h"
#include "game/MyMenuFX.h"
#include "gameswf/edit_text_character.h"

FlashCharacter::~FlashCharacter()
{
}

void FlashCharacter::SetVisible(bool value)
{
    if (validate()) {
        m_edit_text_character->m_unk_9B = value;
    }
}

void FlashCharacter::GetPosition(int &value, int &value2) const
{
    if (validate()) {
        gameswf::edit_text_character *a_edit_text_character = m_edit_text_character;
        MyMenuFX *myMenuFX = m_myMenuFX;
        if (myMenuFX->GetPosition(a_edit_text_character, value, value2)) {
            float amount = static_cast<float>(value) / m_flashManager->m_unk_B4 + 0.5f;
            value = static_cast<int>(floorf(amount));
            amount = static_cast<float>(value2) / m_flashManager->m_unk_B8 + 0.5f;
            value2 = static_cast<int>(floorf(amount));
        }
    }
}
