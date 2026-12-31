// gameswf/as_object_m2.cpp
#include "gameswf/as_object.h"
#include "gameswf/player.h"
#include "gameswf/as_value.h"
#include "gameswf/hash.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/string_pointer_hash_functor.h"

namespace gameswf {

void as_object::this_alive()
{
    if (!m_smart_ptr_proxy.get_ptr())
        return;

    player *p = m_smart_ptr_proxy.get_ptr();
    if (m_unk_34 == p->m_unk_30)
        return;

    m_unk_34 = p->m_unk_30;

    typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
    for (MemberHash::iterator it = m_unk_C.begin(); it != m_unk_C.end(); ++it) {
        as_object *obj = (it->second.m_unk_1 == 5) ? reinterpret_cast<as_object *>(it->second.m_tu_string) : 0;
        if (obj) {
            player *curPlayer = m_smart_ptr_proxy.get_ptr();
            if (obj->m_unk_34 != curPlayer->m_unk_30)
                obj->this_alive();
        }
    }

    if (m_proto.get_ptr())
        m_proto->this_alive();

    if (m_as_value.m_unk_1 == 5 && m_as_value.m_tu_string)
        reinterpret_cast<as_object *>(m_as_value.m_tu_string)->this_alive();
}

}
