#include "all.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/as_environment.h"
#include "gameswf/character.h"
#include "gameswf/fn_call.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/sprite_definition.h"
#include "gameswf/sprite_instance.h"

void gameswf::sprite_end_fill(const gameswf::fn_call &a_fn_call)
{
    gameswf::sprite_instance *object = static_cast<gameswf::sprite_instance *>(gameswf::sprite_getptr(a_fn_call));
    object->get_canvas()->end_fill();
}

void gameswf::as_global_movieclip_ctor(const gameswf::fn_call &a_fn_call)
{
    gameswf::as_environment *a_as_environment = a_fn_call.m_as_environment;
    if (a_as_environment->m_smart_ptr_proxy.m_player && !a_as_environment->m_smart_ptr_proxy.m_weak_proxy->m_unk_4) {
        a_as_environment->m_smart_ptr_proxy.set_ref(0);
        a_as_environment->m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::root *object = reinterpret_cast<gameswf::player *>(a_as_environment->m_smart_ptr_proxy.m_player)->get_root();
    a_as_environment = a_fn_call.m_as_environment;
    if (a_as_environment->m_smart_ptr_proxy.m_player && !a_as_environment->m_smart_ptr_proxy.m_weak_proxy->m_unk_4) {
        a_as_environment->m_smart_ptr_proxy.set_ref(0);
        a_as_environment->m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::player *a_player = reinterpret_cast<gameswf::player *>(a_as_environment->m_smart_ptr_proxy.m_player);
    gameswf::sprite_definition *a_sprite_definition = new (swf::MEM_HINT_0) gameswf::sprite_definition(a_player, 0);
    a_as_environment = a_fn_call.m_as_environment;
    if (a_as_environment->m_smart_ptr_proxy.m_player && !a_as_environment->m_smart_ptr_proxy.m_weak_proxy->m_unk_4) {
        a_as_environment->m_smart_ptr_proxy.set_ref(0);
        a_as_environment->m_smart_ptr_proxy.m_player = 0;
    }
    a_player = reinterpret_cast<gameswf::player *>(a_as_environment->m_smart_ptr_proxy.m_player);
    gameswf::character *a_character = object->get_root_movie();
    gameswf::sprite_instance *a_sprite_instance = new (swf::MEM_HINT_0) gameswf::sprite_instance(a_player, a_sprite_definition, object, a_character, 0);
    a_fn_call.m_unk_0->set_as_object(a_sprite_instance);
}
