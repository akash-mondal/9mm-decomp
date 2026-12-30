#include "gameswf/font.h"
#include "functions.h"
#include "globals.h"

bool gameswf::font::is(int value) const
{
    if (value == 0x13) {
        return true;
    }
    return value == 10;
}
