#include "functions.h"
#include "globals.h"
#include "gameswf/zlib_adapter/inflater_impl.h"

bool gameswf::zlib_adapter::inflate_write(const void *data, int value, void *data2)
{
    return 0;
}

extern "C" int inflateEnd(...);

int gameswf::zlib_adapter::inflate_close(void *data)
{
    reinterpret_cast<gameswf::zlib_adapter::inflater_impl *>(data)->rewind_unused_bytes();
    int number = inflateEnd(reinterpret_cast<int>(data) + 4);
    if (data) {
        gameswf::free_internal(data, 0);
    }
    if (!number) {
        return 0;
    }
    return 5;
}
