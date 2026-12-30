#include "gameswf/canvas.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/player.h"
#include "gameswf/shape_character_def.h"

bool gameswf::canvas::is(int value) const
{
    if (value == 0x14) {
        return true;
    }
    return value == 10;
}

gameswf::canvas::~canvas()
{
}

void gameswf::canvas::end_fill()
{
    if (m_unk_98 >= 0) {
        close_path();
    }
    m_unk_98 = -1;
    m_unk_90 = 0;
}

gameswf::canvas::canvas(gameswf::player *a_player)
    : gameswf::shape_character_def(a_player)
{
    m_unk_88 = 0.0f;
    m_unk_8C = 0.0f;
    m_unk_90 = 0;
    m_unk_94 = 0;
    m_unk_98 = -1;
}
