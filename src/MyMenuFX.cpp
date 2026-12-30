#include "game/MyMenuFX.h"
#include "gameswf/character.h"

MyMenuFX::~MyMenuFX()
{
}

bool MyMenuFX::GetPosition(gameswf::character *character, int &x, int &y)
{
    if (!character)
        return false;

    x = static_cast<int>(character->m_matrix->m_unk_8 / 20.0f);
    y = static_cast<int>(character->m_matrix->m_unk_14 / 20.0f);
    return true;
}
