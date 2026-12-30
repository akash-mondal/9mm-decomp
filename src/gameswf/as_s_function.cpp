#include "gameswf/as_s_function.h"
#include "gameswf/as_function.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
#include "globals.h"

bool gameswf::as_s_function::get_member(const gameswf::tu_stringi &a_tu_stringi, gameswf::as_value *a_as_value)
{
    if (!gameswf::get_builtin(static_cast<gameswf::builtin_object>(5), a_tu_stringi, a_as_value)) {
        return gameswf::as_function::get_member(a_tu_stringi, a_as_value);
    }
    return 1;
}
