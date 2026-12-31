// Based on public-domain gameswf (tu-testbed): gameswf_object.cpp
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/fn_call.h"
#include "gameswf/hash.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/player.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/weak_ptr.h"
#include "functions.h"

namespace gameswf {

bool as_object::set_member(const tu_stringi &name, const as_value &new_val)
{
    const tu_string *key = reinterpret_cast<const tu_string *>(&name);
    if ((reinterpret_cast<const unsigned char *>(key)[0x13] & 1) == 0) {
        player *p = m_smart_ptr_proxy.get_ptr();
        if (p) {
            key = p->m_permanent_string_cache.get(*key);
        } else {
            key = get_static_string(*key);
        }
    }

    stringi_pointer sp;
    sp.m_tu_string = const_cast<tu_string *>(key);

    typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
    MemberHash::iterator it = m_unk_C.find(sp);
    if (it != m_unk_C.end()) {
        if (it->second.m_unk_1 == 6) {
            as_value old_val;
            if (get_member(*reinterpret_cast<const tu_stringi *>(key), &old_val)) {
                old_val.set_property(new_val);
            }
            return true;
        }
    }

    if (m_unk_34) {
        typedef hash<tu_stringi, as_watch, stringi_hash_functor<tu_stringi> > WatchHash;
        WatchHash *watches = reinterpret_cast<WatchHash *>(m_unk_34);
        as_watch watch;
        watch.m_unk_0 = 0;
        WatchHash::iterator wit = watches->find(*reinterpret_cast<const tu_stringi *>(key));
        if (wit != watches->end()) {
            watch = wit->second;
            if (watch.m_unk_0) {
                as_value old_val;
                if (it != m_unk_C.end()) {
                    old_val = it->second;
                }
                as_value val(new_val);
                player *p = m_smart_ptr_proxy.get_ptr();
                as_environment env(p);
                env.push(watch.m_as_value);
                env.push(val);
                env.push(old_val);
                const char *ks = (key->m_unk_0 != 0xff) ? key->m_unk_1 : key->m_unk_C;
                env.m_as_value.push_back(ks);
                val.drop_refs();
                val.m_unk_1 = 0;
                fn_call call;
                call.m_unk_0 = &val;
                call.m_as_object = this;
                call.m_unk_8 = env.m_as_value.m_unk_0;
                call.m_as_environment = &env;
                call.m_unk_10 = 4;
                call.m_unk_14 = env.m_as_value.size() - 1;
                (*reinterpret_cast<as_function *>(watch.m_unk_0))(call);
                notify_set_member(*reinterpret_cast<const tu_stringi *>(key), val);
                if (it != m_unk_C.end()) {
                    if ((it->second.m_unk_0 & 4) == 0) {
                        it->second = val;
                    }
                } else {
                    m_unk_C.set(sp, val);
                }
                return true;
            }
        }
    }

    notify_set_member(*reinterpret_cast<const tu_stringi *>(key), new_val);

    if (it != m_unk_C.end()) {
        if ((it->second.m_unk_0 & 4) == 0) {
            it->second = new_val;
        }
    } else {
        m_unk_C.set(sp, new_val);
    }
    return true;
}

} // namespace gameswf
