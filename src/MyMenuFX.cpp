#include "game/MyMenuFX.h"
#include "gameswf/character.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/rect.h"
#include "functions.h"
#include "globals.h"

DEFINED_IN_HEADER(MyMenuFX::~MyMenuFX() {})

bool MyMenuFX::GetPosition(gameswf::character *character, int &x, int &y)
{
    if (!character)
        return false;

    x = static_cast<int>(character->m_matrix->m_unk_8 / 20.0f);
    y = static_cast<int>(character->m_matrix->m_unk_14 / 20.0f);
    return true;
}

bool MyMenuFX::GetPosition(const std::string &name, int &x, int &y)
{
    return GetPosition(Find(name.c_str()), x, y);
}

bool MyMenuFX::GetBounds(glitch::core::recti &recti2, const char *text)
{
    gameswf::edit_text_character *a_edit_text_character = Find(text);
    return GetBounds(recti2, a_edit_text_character);
}

bool MyMenuFX::GetBounds(glitch::core::recti &recti2, gameswf::character *a_character)
{
    gameswf::rect a_rect;
    if (!a_character) {
        return 0;
    }
    a_character->get_bound(&a_rect);
    recti2.UpperLeftCorner.X = static_cast<int>(a_rect.m_unk_0 / 2e+01f);
    recti2.UpperLeftCorner.Y = static_cast<int>(a_rect.m_unk_8 / 2e+01f);
    recti2.LowerRightCorner.X = static_cast<int>(a_rect.m_unk_4 / 2e+01f);
    recti2.LowerRightCorner.Y = static_cast<int>(a_rect.m_unk_C / 2e+01f);
    return 1;
}
