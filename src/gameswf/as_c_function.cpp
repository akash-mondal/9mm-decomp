// gameswf/as_c_function.cpp
#include "gameswf/as_c_function.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

bool as_c_function::is(int class_id) const
{
    unsigned int result = 1;
    if (class_id == 5)
        return 1;
    if (class_id != 4)
        result = class_id == 0;
    return static_cast<unsigned char>(result);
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
