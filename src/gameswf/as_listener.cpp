// gameswf/as_listener.cpp
#include "gameswf/as_listener.h"
#include "gameswf/as_environment.h"
#include "gameswf/tu_stringi.h"

template<>
struct tu_queue<gameswf::array<gameswf::as_value> >::elem {
    gameswf::array<gameswf::as_value> value;
    elem *next;
};

namespace gameswf {

template<typename T> void destruct(const T *p);

as_listener::~as_listener()
{
    typedef tu_queue<array<as_value> >::elem qelem;
    while (m_unk_4C.m_unk_8) {
        qelem *node = reinterpret_cast<qelem *>(m_unk_4C.m_unk_4);
        m_unk_4C.m_unk_4 = reinterpret_cast<as_object *>(node->next);
        --m_unk_4C.m_unk_8;
        destruct(node);
        if (reinterpret_cast<qelem *>(m_unk_4C.m_unk_0) == node)
            m_unk_4C.m_unk_0 = 0;
    }
    reinterpret_cast<array<weak_ptr<as_object> > *>(&m_listener)->release_buffer();
}

bool as_listener::is(int class_id) const
{
    if (class_id == 0x1e)
        return true;
    return class_id == 0;
}

bool as_listener::get_member(const tu_stringi &name, as_value *val)
{
    if (name.m_string.stricmp(name.m_string.c_str(), "length") == 0) {
        val->set_double(m_listener.size());
    } else {
        val->set_as_object(&(m_listener[name]));
    }
    return true;
}

void as_listener::enumerate(as_environment *env) throw()
{
    m_listener.enumerate(env);
}

}
