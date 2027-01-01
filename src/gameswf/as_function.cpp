#include "gameswf/as_function.h"
#include "gameswf/player.h"
#include "gameswf/tu_stringi.h"

extern "C" void __cxa_pure_virtual()
{
    abort();
}

namespace gameswf {

static char buffer[50];

void as_function::this_alive()
{
    if (m_smart_ptr_proxy.get_ptr() && m_unk_34 == reinterpret_cast<player *>(m_smart_ptr_proxy.proxy().m_player)->m_unk_30)
        return;
    as_object::this_alive();
    if (m_unk_38.get_ptr())
        m_unk_38->this_alive();
}

bool as_function::set_member(const tu_stringi &name, const as_value &value)
{
    if (tu_string::stricmp(name.m_string.c_str(), "prototype") == 0) {
        m_unk_38 = value.to_object();
        return true;
    }
    return as_object::set_member(name, value);
}

as_function::~as_function()
{
}

const char *as_function::to_string()
{
    snprintf(buffer, sizeof(buffer), "<function 0x%p>", this);
    return buffer;
}

bool as_function::get_member(const tu_stringi &name, as_value *value)
{
    if (tu_string::stricmp(name.m_string.c_str(), "prototype") == 0) {
        value->set_as_object(m_unk_38.get_ptr());
        return true;
    }
    return as_object::get_member(name, value);
}

const char *as_function::_typeof()
{
    return "function";
}

bool as_function::is(int class_id) const
{
    if (class_id == 4)
        return true;
    return class_id == 0;
}

}
