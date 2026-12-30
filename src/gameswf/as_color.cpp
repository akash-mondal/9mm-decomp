// gameswf/as_color.cpp
#include "gameswf/as_color.h"

namespace gameswf {

as_color::~as_color()
{
}

bool as_color::is(int class_id) const
{
    if (class_id == 0x11)
        return true;
    return class_id == 0;
}

}
