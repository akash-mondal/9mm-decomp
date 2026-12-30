// gameswf/as_event.cpp
#include "gameswf/as_event.h"
#include "gameswf/array.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {

as_event::~as_event()
{
}

bool as_event::is(int class_id) const
{
    if (class_id == 39)
        return true;
    return class_id == 0;
}

as_event::as_event(player *player)
    : as_object(player)
{
    array<weak_ptr<as_object> > m_listeners;
}

}
