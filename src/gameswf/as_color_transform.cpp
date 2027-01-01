#include "gameswf/as_color_transform.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {

as_color_transform::~as_color_transform()
{
}

bool as_color_transform::is(int class_id) const
{
    if (class_id == 0x1c)
        return true;
    return class_id == 0;
}

}
