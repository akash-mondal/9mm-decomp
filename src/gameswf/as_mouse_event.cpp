#include "gameswf/as_mouse_event.h"
#include "gameswf/as_value.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/player.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
#include "globals.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

as_mouse_event::~as_mouse_event()
{
}

bool as_mouse_event::is(int value) const
{
    if (value == 0x28) {
        return true;
    }
    return !value;
}

as_mouse_event *mouse_event_init(player *p)
{
    as_mouse_event *obj = new (static_cast<swf::MemHint>(0)) as_mouse_event(p);
    tu_string click("click");
    const tu_string &cached = *p->m_permanent_string_cache.get(click);
    as_value val;
    val.m_tu_string = 0;
    val.set_tu_string(cached);
    obj->builtin_member("CLICK", val);
    return obj;
}

} // namespace gameswf
