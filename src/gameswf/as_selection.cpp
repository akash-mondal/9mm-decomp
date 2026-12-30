#include "gameswf/as_selection.h"
#include "functions.h"
#include "globals.h"

gameswf::as_selection::~as_selection()
{
}

bool gameswf::as_selection::is(int value) const
{
    if (value == 0x18) {
        return true;
    }
    return !value;
}
