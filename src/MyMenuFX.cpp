#include "game/MyMenuFX.h"
#include "gameswf/character.h"

extern void *g_00514528;

MyMenuFX::~MyMenuFX()
{
    *reinterpret_cast<volatile void **>(this) =
        reinterpret_cast<char *>(g_00514528) + 8;
    *reinterpret_cast<volatile void **>(static_cast<RenderFX::EventListener *>(this)) =
        reinterpret_cast<char *>(g_00514528) + 0x44;
}

bool MyMenuFX::GetPosition(gameswf::character *character, int &x, int &y)
{
    if (!character)
        return false;

    x = static_cast<int>(character->m_matrix->m_unk_8 / 20.0f);
    y = static_cast<int>(character->m_matrix->m_unk_14 / 20.0f);
    return true;
}
