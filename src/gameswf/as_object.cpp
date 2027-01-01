#include "gameswf/as_object.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/player.h"
#include "gameswf/tu_string.h"
#include "gameswf/hash.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/string_pointer_hash_functor.h"
#include <limits>
#include "gameswf/root.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/event_id.h"
#include "gameswf/as_property.h"
#include "gameswf/as_function.h"
#include "gameswf/as_s_function.h"
#include "gameswf/as_3_function.h"
#include "gameswf/cast_to.h"
#include <cstdio>
#include <cstring>
#include "gameswf/fn_call.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/weak_ptr.h"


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

// Based on public-domain gameswf (r1714): gameswf_object.cpp


namespace gameswf {

double as_object::to_number()
{
    const char *str = to_string();
    double val = 0.0;
    if (string_to_number(&val, str))
        return val;
    union { double d; unsigned int u[2]; } nan;
    nan.u[1] = 0xfff80000;
    nan.u[0] = 0;
    return nan.d;
}

as_object *as_object::create_proto(const as_value &constructor)
{
    m_proto = new (static_cast<swf::MemHint>(0)) as_object(m_smart_ptr_proxy.get_ptr());
    m_proto->m_unk_20 = m_unk_20;

    as_object *ctorObj = constructor.to_object();
    if (ctorObj && constructor.to_object()) {
        as_value val;
        constructor.to_object()->get_member(tu_string("prototype").to_tu_stringi(), &val);
        as_object *prototype = val.to_object();

        typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
        MemberHash old_members;
        old_members = m_unk_C;

        prototype->copy_to(this);

        const MemberHash::iterator endIt = old_members.end();
        for (MemberHash::iterator it = old_members.begin(); it != endIt; ++it) {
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
            m_proto->m_as_value = prototype_constructor;
        }
    }

    m_as_value = constructor;
    return m_proto.get_ptr();
}

} // namespace gameswf

// gameswf/as_object_m2.cpp


namespace gameswf {

void as_object::this_alive()
{
    if (!m_smart_ptr_proxy.get_ptr() || m_smart_ptr_proxy.get_ptr()->m_unk_30 == m_unk_34)
        return;

    m_unk_34 = m_smart_ptr_proxy.get_ptr()->m_unk_30;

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


void as_object::enumerate(as_environment *env) throw()
{
    typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
    MemberHash::const_iterator it = m_unk_C.begin();
    while (it != m_unk_C.end()) {
        if (it->second.is_enum()) {
            env->m_as_value.push_back(*it->first.m_tu_string);
        }
        ++it;
    }
}

void as_object::copy_to(as_object *target)
{
    if (target) {
        typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
        for (MemberHash::const_iterator it = m_unk_C.begin(); it != m_unk_C.end(); ++it) {
            target->set_member(it->first.m_tu_string->to_tu_stringi(), it->second);
        }
    }
}

}


void gameswf::as_object::advance(float value)
{
}

bool gameswf::as_object::is(int value) const
{
    return value == 0;
}

gameswf::root *gameswf::as_object::get_root() const
{
    return m_smart_ptr_proxy->get_root();
}

gameswf::as_object *gameswf::as_object::get_global() const
{
    return m_smart_ptr_proxy->get_global();
}

// gameswf/as_object_m1.cpp


namespace gameswf {

extern as_value call_method(const as_value &, as_environment *, const as_value &, int, int, const char *);

as_object *as_object::find_target(const char *path)
{
    if (!*path)
        return this;

    as_value val;
    as_object *target = 0;

    if (*path == '/') {
        player *p = m_smart_ptr_proxy.get_ptr();
        target = reinterpret_cast<as_object *>(p->get_root()->get_root_movie())->find_target(path + 1);
    } else {
        const char *slash = std::strchr(path, '/');
        if (!slash) {
            slash = std::strchr(path, '.');
            if (slash && slash[1] == '.')
                slash = 0;
        }

        if (slash) {
            tu_string name(path, static_cast<int>(slash - path));
            get_member(*reinterpret_cast<const tu_stringi *>(&name), &val);
            as_object *sub = (val.m_unk_1 == 5) ? reinterpret_cast<as_object *>(val.m_tu_string) : 0;
            if (sub)
                target = sub->find_target(slash + 1);
        } else {
            tu_string name(path);
            get_member(*reinterpret_cast<const tu_stringi *>(&name), &val);
            target = (val.m_unk_1 == 5) ? reinterpret_cast<as_object *>(val.m_tu_string) : 0;
        }
    }

    return target;
}

bool as_object::on_event(const event_id &id)
{
    bool called = false;
    const tu_stringi &method_name = *id.get_function_name();
    if (method_name.m_string.length() > 0) {
        as_value method;
        if (get_member(method_name, &method)) {
            as_environment env(m_smart_ptr_proxy.get_ptr());

            int nargs = 0;
            if (id.m_unk_4) {
                nargs = id.m_unk_4->size();
                for (int i = nargs - 1; i >= 0; --i) {
                    env.push((*id.m_unk_4)[i]);
                }
            }

            call_method(method, &env, this, nargs, env.get_top_index(), "???");
            called = true;
        }
    }
    return called;
}

void as_object::clear_refs(hash<as_object *, bool, fixed_size_hash<as_object *> > *visited, as_object *this_ptr)
{
    if (visited->get(this, NULL)) {
        return;
    }
    visited->set(this, true);

    as_value empty;
    typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
    for (MemberHash::iterator it = m_unk_C.begin(); it != m_unk_C.end(); ++it) {
        as_value &value = it->second;
        if (value.m_unk_1 == 5 && value.m_tu_string) {
            as_object *obj = value.to_object();
            if (obj == this_ptr) {
                value.set_undefined();
            } else {
                obj->clear_refs(visited, this_ptr);
            }
            continue;
        }

        as_property *prop = it->second.to_property();
        if (prop) {
            if (reinterpret_cast<as_object *>(it->second.get_property_target()) == this_ptr) {
                it->second.set_property_target(NULL);
            }
        }
    }

    if (m_proto.get_ptr()) {
        if (m_proto.get_ptr() == this_ptr)
            m_proto = 0;
        else
            m_proto->clear_refs(visited, this_ptr);
    }

    if (m_as_value.m_unk_1 == 5 && m_as_value.m_tu_string) {
        as_object *obj = reinterpret_cast<as_object *>(m_as_value.m_tu_string);
        if (this_ptr == obj) {
            m_as_value.drop_refs();
            m_as_value.m_unk_1 = 0;
        } else {
            obj->clear_refs(visited, this_ptr);
        }
    }
}

void as_object::dump(tu_string &tabs)
{
    tabs += "  ";
    std::printf("%s*** object 0x%p ***\n", tabs.c_str(), this);

    typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
    for (MemberHash::const_iterator it = m_unk_C.begin(); it != m_unk_C.end(); ++it) {
        const as_value &val = it->second;
        if (val.is_property()) {
            // the original hands the getter and setter objects to printf; its compiler puts a trap in place of such a call
            __builtin_trap();
        } else if (val.is_function()) {
            if (cast_to<as_s_function>(val.to_object())) {
                std::printf("%s%s: <as_s_function 0x%p>\n", tabs.c_str(), it->first.m_tu_string->c_str(), val.to_object());
            } else if (cast_to<as_3_function>(val.to_object())) {
                std::printf("%s%s: <as_3_function 0x%p>\n", tabs.c_str(), it->first.m_tu_string->c_str(), val.to_object());
            } else {
                std::printf("%s%s: <as_c_function 0x%p>\n", tabs.c_str(), it->first.m_tu_string->c_str(), val.to_object());
            }
        } else if (val.is_object()) {
            std::printf("%s%s: <as_object 0x%p>\n", tabs.c_str(), it->first.m_tu_string->c_str(), val.to_object());
        } else {
            std::printf("%s%s: %s\n", tabs.c_str(), it->first.m_tu_string->c_str(), it->second.to_string());
        }
    }

    if (m_proto.get_ptr() != NULL)
        m_proto->dump(tabs);

    tabs.resize(tabs.size() - 2);
}

}

// Based on public-domain gameswf (tu-testbed): gameswf_object.cpp


namespace gameswf {

typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
typedef hash<tu_stringi, as_object::as_watch, stringi_hash_functor<tu_stringi> > WatchHash;

template<> MemberHash::iterator MemberHash::find(const stringi_pointer &);
template<> void MemberHash::set(const stringi_pointer &, const as_value &);
template<> bool WatchHash::get(const tu_stringi &, as_object::as_watch *) const;

bool as_object::set_member(const tu_stringi &name, const as_value &new_val)
{
    // members are found by the address of their shared name
    const tu_string *key = reinterpret_cast<const tu_string *>(&name);
    if (!key->m_flag) {
        if (m_smart_ptr_proxy.get_ptr() != NULL) {
            key = m_smart_ptr_proxy.get_ptr()->m_permanent_string_cache.get(*key);
        } else {
            key = get_static_string(*key);
        }
    }

    MemberHash::iterator it = m_unk_C.find(key);
    bool found = false;
    if (it != m_unk_C.end()) {
        found = true;
        if (it->second.is_property()) {
            as_value property;
            if (get_member(key->to_tu_stringi(), &property)) {
                property.set_property(new_val);
            }
            return true;
        }
    }

    if (m_as_object) {
        as_value old_val = found ? it->second : as_value();
        as_value val(new_val);
        as_watch watch;
        m_as_object->get(key->to_tu_stringi(), &watch);
        if (watch.m_unk_0) {
            as_environment env(m_smart_ptr_proxy.get_ptr());
            env.push(watch.m_as_value);
            env.push(val);
            env.push(old_val);
            env.push(key->c_str());
            val.set_undefined();
            (*watch.m_unk_0)(fn_call(&val, this, &env, 4, env.get_top_index(), key->c_str()));
        }
    }

    notify_set_member(key->to_tu_stringi(), new_val);

    if (found) {
        if (it->second.is_readonly() == false) {
            it->second = new_val;
        }
    } else {
        m_unk_C.set(key, new_val);
    }
    return true;
}

} // namespace gameswf
