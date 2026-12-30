#include "game/FlashCharacter.h"

FlashCharacter::FlashCharacter(const FlashCharacter &other)
    : gameswf::tu_string(other)
    , m_flashManager(other.m_flashManager)
    , m_myMenuFX(other.m_myMenuFX)
    , m_edit_text_character(other.m_edit_text_character)
    , m_unk_20(other.m_unk_20)
    , m_unk_24(0.0f)
{
}

FlashCharacter &FlashCharacter::operator=(const FlashCharacter &other)
{
    if (this == &other)
        return *this;

    gameswf::tu_string::operator=(other);
    m_edit_text_character = other.m_edit_text_character;
    m_flashManager = other.m_flashManager;
    m_myMenuFX = other.m_myMenuFX;
    m_unk_20 = other.m_unk_20;
    m_unk_24 = other.m_unk_24;
    return *this;
}
