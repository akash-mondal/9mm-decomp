#include "gameswf/image_base.h"
#include "functions.h"
#include "globals.h"

bool gameswf::buffered_write(const void *data, int value, void *data2)
{
    return 0;
}

int gameswf::scanline(gameswf::image_base *a_image_base, int value)
{
    return reinterpret_cast<int>(&a_image_base->m_unk_8[value * a_image_base->m_unk_14]);
}

int gameswf::buffered_tell(const void *data)
{
    return static_cast<const int *>(data)[0x401] + static_cast<const int *>(data)[0x403];
}

bool gameswf::buffered_close(void *data)
{
    if (data) {
        gameswf::free_internal(data, 0);
    }
    return 0;
}
