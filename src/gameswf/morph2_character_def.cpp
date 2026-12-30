#include "gameswf/morph2_character_def.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/player.h"
#include "gameswf/shape_character_def.h"

gameswf::morph2_character_def::~morph2_character_def()
{
    gameswf::destruct(m_unk_8C);
    gameswf::destruct(m_unk_88);
}

gameswf::morph2_character_def::morph2_character_def(gameswf::player *a_player)
    : gameswf::shape_character_def(a_player)
{
    m_unk_9C = -1.0f;
    m_mesh_set = 0;
    gameswf::shape_character_def *a_shape_character_def = new (swf::MEM_HINT_0) gameswf::shape_character_def(a_player);
    m_unk_88 = a_shape_character_def;
    gameswf::shape_character_def *a_shape_character_def2 = new (swf::MEM_HINT_0) gameswf::shape_character_def(a_player);
    m_unk_8C = a_shape_character_def2;
}
