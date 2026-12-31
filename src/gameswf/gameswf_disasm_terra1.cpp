// Based on public-domain gameswf (tu-testbed): gameswf_disasm.cpp
#include "std.h"

namespace gameswf {

int read_vu30(int &result, const unsigned char *args)
{
    result = args[0];
    if ((result & 0x00000080) == 0)
        return 1;

    result = (result & 0x0000007F) | (args[1] << 7);
    if ((result & 0x00004000) == 0)
        return 2;

    result = (result & 0x00003FFF) | (args[2] << 14);
    if ((result & 0x00200000) == 0)
        return 3;

    result = (result & 0x001FFFFF) | (args[3] << 21);
    if ((result & 0x10000000) == 0)
        return 4;

    result = (result & 0x0FFFFFFF) | (args[4] << 28);
    return 5;
}

} // namespace gameswf
