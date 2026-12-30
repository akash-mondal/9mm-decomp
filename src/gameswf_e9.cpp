#include "all.h"
#include "functions.h"
#include "globals.h"

void gameswf::sprite_end_fill(const gameswf::fn_call &a_fn_call)
{
    gameswf::sprite_instance *object = static_cast<gameswf::sprite_instance *>(gameswf::sprite_getptr(a_fn_call));
    object->get_canvas()->end_fill();
}
