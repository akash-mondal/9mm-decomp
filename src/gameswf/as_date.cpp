// gameswf/as_date.cpp
#include "gameswf/as_date.h"

namespace gameswf {

as_date::~as_date()
{
}

bool as_date::is(int class_id) const
{
    if (class_id == 31)
        return true;
    return class_id == 0;
}

}
