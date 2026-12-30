#include "gameswf/as_mcloader.h"
#include "functions.h"
#include "globals.h"

bool gameswf::as_mcloader::is(int value) const
{
    if (value == 0x24) {
        return true;
    }
    return !value;
}
