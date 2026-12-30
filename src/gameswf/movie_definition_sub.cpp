#include "gameswf/movie_definition_sub.h"
#include "functions.h"
#include "globals.h"

bool gameswf::movie_definition_sub::is_multithread() const
{
    return 0;
}

bool gameswf::movie_definition_sub::is(int value) const
{
    if (value == 9) {
        return true;
    }
    return value == 10;
}
