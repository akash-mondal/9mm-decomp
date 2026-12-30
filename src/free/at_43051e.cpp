#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"

bool sprite_can_handle_mouse_event_callback(gameswf::character *a_character)
{
    return CanHandleMouseEvent(a_character);
}
