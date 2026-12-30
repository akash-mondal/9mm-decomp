#include "gameswf/button_character_instance.h"
#include "gameswf/character_def.h"
#include "functions.h"
#include "globals.h"

gameswf::character_def *gameswf::button_character_instance::get_character_def()
{
    return m_character_def;
}

bool gameswf::button_character_instance::can_handle_mouse_event()
{
    return 1;
}
