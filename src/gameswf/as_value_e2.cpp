#include "gameswf/as_value.h"
#include "gameswf/as_c_function.h"
#include "gameswf/fn_call.h"
#include "functions.h"
#include "globals.h"

void gameswf::as_value::set_as_c_function(void (*a1)(const gameswf::fn_call &))
{
    gameswf::as_c_function *a_as_c_function = new (swf::MEM_HINT_0) gameswf::as_c_function(0, a1);
    set_as_object(a_as_c_function);
}
