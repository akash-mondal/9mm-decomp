#include "gameswf/array.h"
#include "gameswf/tu_file.h"

namespace gameswf {

void write_coord_array(tu_file *out, const array<float> &coords)
{
    const int count = coords.size();
    out->write_le32(count);
    for (int i = 0; i < count; ++i)
        out->write_float32(coords[i]);
}

}
