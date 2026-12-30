#include "gameswf/stream.h"
#include "functions.h"
#include "globals.h"

bool gameswf::stream::read_bool()
{
    return read_uint(1) != 0;
}

gameswf::stream::~stream()
{
}
