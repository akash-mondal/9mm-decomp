#include "gameswf/membuf.h"
#include "functions.h"
#include "globals.h"

int gameswf::membuf::capacity(int value)
{
    if (value) {
        return (value + 0xffU) & 0xffffff00;
    }
    return 0x100;
}
