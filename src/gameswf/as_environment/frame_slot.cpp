#include "gameswf/as_environment.h"

namespace gameswf {

as_environment::frame_slot::~frame_slot() throw()
{
}

as_environment::frame_slot::frame_slot(const frame_slot &other)
    : m_name(other.m_name), m_as_value(other.m_as_value)
{
}

as_environment::frame_slot::frame_slot(const tu_string &name,
                                       const as_value &value) throw()
    : m_name(name), m_as_value(value)
{
}

}
