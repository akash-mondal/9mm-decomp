#include "gameswf/as_point.h"
#include "functions.h"
#include "globals.h"

bool gameswf::as_point::is(int value) const
{
    if (value == 0x19) {
        return true;
    }
    return !value;
}
