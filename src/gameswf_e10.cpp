#include "all.h"
#include "functions.h"
#include "globals.h"

void gameswf::sprite_get_bytes_loaded(const gameswf::fn_call &a_fn_call)
{
    gameswf::sprite_instance *a_sprite_instance = static_cast<gameswf::sprite_instance *>(gameswf::sprite_getptr(a_fn_call));
    a_fn_call.m_unk_0->set_double(static_cast<double>(a_sprite_instance->get_loaded_bytes()));
}

void gameswf::sprite_get_bytes_total(const gameswf::fn_call &a_fn_call)
{
    gameswf::sprite_instance *a_sprite_instance = static_cast<gameswf::sprite_instance *>(gameswf::sprite_getptr(a_fn_call));
    a_fn_call.m_unk_0->set_double(static_cast<double>(a_sprite_instance->get_file_bytes()));
}

void gameswf::sprite_get_depth(const gameswf::fn_call &a_fn_call)
{
    a_fn_call.m_unk_0->set_double(static_cast<double>(static_cast<int>(static_cast<unsigned int>(*reinterpret_cast<unsigned short *>(&gameswf::sprite_getptr(a_fn_call)[2].m_unk_20.m_player)) - 0x4000)));
}

void gameswf::sprite_getnexthighestdepth(const gameswf::fn_call &a_fn_call)
{
    gameswf::sprite_instance *a_sprite_instance = static_cast<gameswf::sprite_instance *>(gameswf::sprite_getptr(a_fn_call));
    a_fn_call.m_unk_0->set_double(static_cast<double>(a_sprite_instance->get_highest_depth() + -0x4000));
}
