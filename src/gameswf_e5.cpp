#include "gameswf/as_environment.h"
#include "gameswf/as_mcloader.h"
#include "gameswf/fn_call.h"
#include "gameswf/player.h"
#include "functions.h"
#include "globals.h"

void gameswf::as_global_mcloader_ctor(const gameswf::fn_call &a_fn_call)
{
    gameswf::as_environment *a_as_environment = a_fn_call.m_as_environment;
    if (a_as_environment->m_smart_ptr_proxy.m_player && !a_as_environment->m_smart_ptr_proxy.m_weak_proxy->m_unk_4) {
        a_as_environment->m_smart_ptr_proxy.set_ref(0);
        a_as_environment->m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::player *a_player = reinterpret_cast<gameswf::player *>(a_as_environment->m_smart_ptr_proxy.m_player);
    gameswf::as_mcloader *object = new (swf::MEM_HINT_0) gameswf::as_mcloader(a_player);
    a_fn_call.m_unk_0->set_as_object(object);
}
