// gameswf/as_c_function.cpp
#include "gameswf/as_c_function.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

static inline bool isObject(int class_id) { return class_id == 0; }
static inline bool isFunction(int class_id) { return class_id == 4 ? true : isObject(class_id); }

bool as_c_function::is(int class_id) const
{
    return class_id == 5 ? true : isFunction(class_id);
}

as_c_function::~as_c_function()
{
}

as_c_function::as_c_function(player *player, void (*func)(const fn_call &))
    : as_function(player),
      m_unk_3C(func)
{
    as_object *object = new (swf::MEM_HINT_0) as_object(player);
    m_unk_38 = object;
}

void as_c_function::operator()(const fn_call &fn)
{
    if (m_unk_3C)
        m_unk_3C(fn);
}

}
