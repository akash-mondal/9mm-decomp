#include "gameswf/as_date.h"
#include "gameswf/fn_call.h"
#include "functions.h"
#include "globals.h"

void gameswf::as_global_date_ctor(const gameswf::fn_call &a_fn_call)
{
    gameswf::as_date *object = new (swf::MEM_HINT_0) gameswf::as_date(a_fn_call);
    if (object) {
        object->add_ref();
        a_fn_call.m_unk_0->set_as_object(object);
        object->drop_ref();
        return;
    }
    a_fn_call.m_unk_0->set_as_object(0);
}
