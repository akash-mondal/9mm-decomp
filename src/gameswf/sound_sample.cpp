#include "gameswf/sound_sample.h"
#include "functions.h"
#include "globals.h"

bool gameswf::sound_sample::is(int value) const
{
    if (value == 0xd) {
        return true;
    }
    return value == 10;
}
