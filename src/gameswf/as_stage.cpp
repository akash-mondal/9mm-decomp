#include "gameswf/as_stage.h"
#include "functions.h"
#include "globals.h"

gameswf::as_stage::~as_stage()
{
}

bool gameswf::as_stage::is(int value) const
{
    if (value == 0x15) {
        return true;
    }
    return !value;
}
