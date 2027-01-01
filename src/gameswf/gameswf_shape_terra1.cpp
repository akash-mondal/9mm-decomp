// gameswf r1714 (public domain, Thatcher Ulrich / Vitaly Alexeev)
#include "gameswf/shape_character_def.h"
#include "gameswf/mesh_set.h"
#include "functions.h"
#include "gameswf/character_def.h"
#include "gameswf/player.h"
#include "globals.h"

namespace gameswf {

mesh_set::layer::~layer()
{
    for (int i = 0; i < m_unk_10.size(); ++i) {
        destruct(m_unk_10[i]);
    }
    for (int i = 0; i < m_unk_4; ++i) {
        destruct(reinterpret_cast<mesh **>(m_unk_0)[i]);
    }
    reinterpret_cast<gameswf::array<mesh *> *>(this)->~array();
}

shape_character_def::~shape_character_def()
{
    for (int i = 0; i < m_unk_78.size(); ++i) {
        gameswf::destruct<gameswf::mesh_set>(m_unk_78[i]);
    }
}

}

gameswf::shape_character_def::shape_character_def(gameswf::player *a_player)
    : gameswf::character_def(a_player)
{
    m_unk_24.m_unk_0 = 0;
    m_unk_24.m_unk_4 = 0;
    m_unk_24.m_unk_8 = 0;
    m_unk_24.m_unk_C = 0;
    m_unk_34.m_unk_0 = 0;
    m_unk_34.m_unk_4 = 0;
    m_unk_34.m_unk_8 = 0;
    m_unk_34.m_unk_C = 0;
    m_unk_44.m_unk_0 = 0;
    m_unk_44.m_unk_4 = 0;
    m_unk_44.m_unk_8 = 0;
    m_unk_44.m_unk_C = 0;
    m_unk_74 = 0;
    m_unk_75 = 0;
    m_unk_78.m_unk_0 = 0;
    m_unk_78.m_unk_4 = 0;
    m_unk_78.m_unk_8 = 0;
    m_unk_78.m_unk_C = 0;
}
