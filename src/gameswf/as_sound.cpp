#include "gameswf/as_sound.h"
#include "functions.h"
#include "globals.h"

bool gameswf::as_sound::is(int value) const
{
    if (value == 0x12) {
        return true;
    }
    return !value;
}
