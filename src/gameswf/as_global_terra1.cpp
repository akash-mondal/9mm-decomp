// Based on public-domain gameswf (tu-testbed): gameswf_as_classes/as_global.cpp
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_timer.h"
#include "gameswf/as_value.h"
#include "gameswf/character.h"
#include "gameswf/fn_call.h"
#include "gameswf/hash.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/string_pointer_hash_functor.h"
#include "gameswf/tu_string.h"
#include "gameswf/weak_ptr.h"
#include "functions.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

static inline player *fn_player(const fn_call &fn)
{
    weak_ptr<player> *wp = reinterpret_cast<weak_ptr<player> *>(&fn.m_as_environment->m_smart_ptr_proxy);
    wp->check_proxy();
    return wp->m_player;
}

static inline const as_value &fn_arg(const fn_call &fn, int n)
{
    return fn.m_as_environment->m_as_value[fn.m_unk_14 - n];
}

void as_global_setinterval(const fn_call &fn)
{
    as_timer *timer = 0;
    as_value this_value;
    as_value func;
    int first_arg;
    if (fn_arg(fn, 0).is_function()) {
        func = fn_arg(fn, 0);
        first_arg = 1;
    } else {
        this_value = fn_arg(fn, 0);
        as_value method = fn_arg(fn, 1);
        this_value.to_object()->get_member(*reinterpret_cast<const tu_stringi *>(method.to_tu_string()), &func);
        first_arg = 2;
    }

    if (func.is_function() && first_arg < fn.m_unk_10) {
        as_value interval = fn_arg(fn, first_arg);
        double iv = interval.to_number();
        timer = new (static_cast<swf::MemHint>(0)) as_timer(this_value, func, iv, fn, first_arg + 1);
    }
    fn.m_unk_0->set_as_object(timer);
}

void as_global_assetpropflags(const fn_call &fn)
{
    player *p = fn_player(fn);
    int version = p->get_root()->get_movie_version();

    as_object *obj = fn_arg(fn, 0).to_object();
    if (!obj) {
        log_error("error: assetpropflags for NULL object\n");
        return;
    }

    as_object *props = fn_arg(fn, 1).to_object();
    const int mask = 7;
    int true_flags = static_cast<int>(fn_arg(fn, 2).to_number()) & mask;
    int false_flags = (fn.m_unk_10 == 3 ? (version == 5 ? ~0 : 0) : static_cast<int>(fn_arg(fn, 3).to_number())) & mask;

    if (false_flags == 0 && true_flags == 0) {
        props = 0;
        false_flags = 0;
        true_flags = 1;
    }

    typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
    if (!props) {
        for (MemberHash::const_iterator it = obj->m_unk_C.begin(); it != obj->m_unk_C.end(); ++it) {
            const as_value &val = it->second;
            int flags = val.m_unk_0;
            flags &= false_flags;
            flags |= true_flags;
            const_cast<as_value &>(val).m_unk_0 = static_cast<unsigned char>(flags);
        }
    } else {
        for (MemberHash::const_iterator it = props->m_unk_C.begin(); it != props->m_unk_C.end(); ++it) {
            const as_value &key = it->second;
            if (key.is_string()) {
                stringi_pointer sp;
                sp.m_tu_string = key.to_tu_string();
                MemberHash::iterator obj_it = obj->m_unk_C.find(sp);
                if (obj_it != obj->m_unk_C.end()) {
                    const as_value &val = obj_it->second;
                    int flags = val.m_unk_0;
                    flags &= false_flags;
                    flags |= true_flags;
                    const_cast<as_value &>(val).m_unk_0 = static_cast<unsigned char>(flags);
                }
            }
        }
    }
}

} // namespace gameswf
