#include "gameswf/sprite_instance.h"
#include "functions.h"
#include "globals.h"

bool gameswf::sprite_instance::hit_test(float value, float value2)
{
    return hit_test(value, value2, 1);
}
