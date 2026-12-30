#include "gameswf/as_object.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_stringi.h"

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

void gameswf::as_object::set_ctor(const gameswf::as_value &value)
{
    m_as_value.operator=(value);
}

bool gameswf::as_object::get_member(int value, gameswf::as_value *a_as_value)
{
    return 0;
}

bool gameswf::as_object::set_member(int value, const gameswf::as_value &a_as_value)
{
    return 0;
}

void gameswf::as_object::notify_set_member(const gameswf::tu_stringi &a_tu_stringi, const gameswf::as_value &a_as_value)
{
}

const char *gameswf::as_object::to_string()
{
    return "[object Object]";
}

bool gameswf::as_object::get_ctor(gameswf::as_value *a_as_value) const
{
    if (!m_as_value.is_function()) {
        return 0;
    }
    a_as_value->operator=(m_as_value);
    return 1;
}
