#include "gameswf/as_timer.h"
#include "functions.h"
#include "globals.h"

bool gameswf::as_timer::is(int value) const
{
    if (value == 0x25) {
        return true;
    }
    return !value;
}

gameswf::as_timer::~as_timer()
{
}
