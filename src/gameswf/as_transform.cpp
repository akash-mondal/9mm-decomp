#include "gameswf/as_transform.h"
#include "functions.h"
#include "globals.h"

bool gameswf::as_transform::is(int value) const
{
    if (value == 0x1b) {
        return true;
    }
    return !value;
}
