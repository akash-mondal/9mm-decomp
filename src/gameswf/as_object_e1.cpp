#include "gameswf/as_object.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/as_environment.h"

bool gameswf::as_object::to_bool()
{
    return 1;
}

gameswf::as_object *gameswf::as_object::get_proto() const
{
    return m_proto.m_traits_info;
}

const char *gameswf::as_object::_typeof()
{
    return "object";
}

gameswf::as_environment *gameswf::as_object::get_environment()
{
    return 0;
}
