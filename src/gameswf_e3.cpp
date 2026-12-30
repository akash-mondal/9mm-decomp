#include "all.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/fn_call.h"

void gameswf::key_is_toggled(const gameswf::fn_call &a_fn_call)
{
    a_fn_call.m_unk_0->set_bool(0);
}

void gameswf::as_global_get_active_controller(const gameswf::fn_call &a_fn_call)
{
    a_fn_call.m_unk_0->set_double(static_cast<double>(a_fn_call.get_root()->m_unk_50));
}
