#include "game/MenuFX.h"

void MenuFX::SetFocusDefault()
{
    gameswf::array<gameswf::character *> *characters =
        reinterpret_cast<gameswf::array<gameswf::character *> *>(
            FindCharacters(m_character, "btn", 3));

    if (characters->m_unk_4 > 0) {
        gameswf::character *first =
            reinterpret_cast<gameswf::character **>(
                const_cast<char *>(characters->m_unk_0))[0];
        SetFocus(first, 0);
    } else {
        ResetFocus(0);
    }
}
