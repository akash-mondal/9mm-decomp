#include "gameswf/as_value.h"
#include "globals.h"

bool gameswf::as_value::operator!=(const gameswf::as_value &a_as_value) const
{
    return !operator==(a_as_value);
}
