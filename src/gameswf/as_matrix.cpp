#include "gameswf/as_matrix.h"
#include "functions.h"
#include "globals.h"

gameswf::as_matrix::~as_matrix()
{
}

bool gameswf::as_matrix::is(int value) const
{
    if (value == 0x1a) {
        return true;
    }
    return !value;
}
