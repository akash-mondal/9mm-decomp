// Based on public-domain gameswf (r1714): gameswf_object.cpp

#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/player.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/hash.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/string_pointer_hash_functor.h"
#include "functions.h"
#include <limits>

namespace gameswf {

double as_object::to_number()
{
    const char *str = to_string();
    double val = 0.0;
    if (string_to_number(&val, str))
        return val;
    double zero = 0.0;
    return zero / zero;
}

as_object *as_object::create_proto(const as_value &constructor)
{
    m_proto = new (static_cast<swf::MemHint>(0)) as_object(m_smart_ptr_proxy.get_ptr());
    m_proto->m_unk_20 = m_unk_20;

    if (constructor.to_object()) {
        as_value val;
        tu_string protoName("prototype");
        constructor.to_object()->get_member(*reinterpret_cast<const tu_stringi *>(&protoName), &val);
        as_object *prototype = val.to_object();

        typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
        MemberHash old_members;
        old_members = m_unk_C;

        prototype->copy_to(this);

        for (MemberHash::iterator it = old_members.begin(); it != old_members.end(); ++it) {
            as_value cur;
            const tu_stringi &name = *reinterpret_cast<const tu_stringi *>(it->first.m_tu_string);
            if (get_member(name, &cur)) {
                if (cur.m_unk_1 == 6 && it->second.m_unk_1 != 6) {
                    cur.set_property(it->second);
                } else if (cur != it->second) {
                    set_member(name, it->second);
                }
            }
        }

        as_value prototype_constructor;
        if (prototype->get_ctor(&prototype_constructor)) {
            m_proto->create_proto(prototype_constructor);
        }
    }

    set_ctor(constructor);
    return m_proto.get_ptr();
}

} // namespace gameswf
