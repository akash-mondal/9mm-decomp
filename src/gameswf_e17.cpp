#include "gameswf/image_base.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/image_rgb.h"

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

gameswf::image_rgb *gameswf::create_rgb(int value, int value2)
{
    gameswf::image_rgb *object = new (swf::MEM_HINT_0) gameswf::image_rgb(value, value2);
    return object;
}

float gameswf::fclamp(float value, float value2, float value3)
{
    double amount = fmin(static_cast<double>(value), static_cast<double>(value3));
    return static_cast<float>(fmax(static_cast<double>(value2), amount));
}
