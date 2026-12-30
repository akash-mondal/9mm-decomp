#include "gameswf/shape_character_def.h"
#include "globals.h"

gameswf::shape_character_def &gameswf::shape_character_def::operator=(const gameswf::shape_character_def &a_shape_character_def)
{
    m_unk_24 = a_shape_character_def.m_unk_24;
    m_unk_34 = a_shape_character_def.m_unk_34;
    m_unk_44 = a_shape_character_def.m_unk_44;
    m_unk_54.m_unk_0 = a_shape_character_def.m_unk_54.m_unk_0;
    m_unk_54.m_unk_4 = a_shape_character_def.m_unk_54.m_unk_4;
    m_unk_54.m_unk_8 = a_shape_character_def.m_unk_54.m_unk_8;
    m_unk_54.m_unk_C = a_shape_character_def.m_unk_54.m_unk_C;
    m_unk_64.m_unk_0 = a_shape_character_def.m_unk_64.m_unk_0;
    m_unk_64.m_unk_4 = a_shape_character_def.m_unk_64.m_unk_4;
    m_unk_64.m_unk_8 = a_shape_character_def.m_unk_64.m_unk_8;
    m_unk_64.m_unk_C = a_shape_character_def.m_unk_64.m_unk_C;
    m_unk_74 = a_shape_character_def.m_unk_74;
    m_unk_75 = a_shape_character_def.m_unk_75;
    return *this;
}
