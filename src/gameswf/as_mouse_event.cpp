#include "gameswf/as_mouse_event.h"
#include "functions.h"
#include "globals.h"

gameswf::as_mouse_event::~as_mouse_event()
{
}

bool gameswf::as_mouse_event::is(int value) const
{
    if (value == 0x28) {
        return true;
    }
    return !value;
}
