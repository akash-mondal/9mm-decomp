#include "gameswf/as_environment.h"
#include "gameswf/as_mcloader.h"
#include "gameswf/fn_call.h"
#include "gameswf/player.h"
#include "functions.h"
#include "globals.h"

void gameswf::as_global_mcloader_ctor(const gameswf::fn_call &a_fn_call)
{
    gameswf::as_mcloader *object = new (swf::MEM_HINT_0) gameswf::as_mcloader(a_fn_call.m_as_environment->get_player());
    a_fn_call.m_unk_0->set_as_object(object);
}
