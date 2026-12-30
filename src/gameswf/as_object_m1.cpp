// gameswf/as_object_m1.cpp
#include "gameswf/as_object.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/event_id.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/hash.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/string_pointer_hash_functor.h"
#include <cstdio>
#include <cstring>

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
    const tu_stringi *name = id.get_function_name();
    int len = (name->m_string.m_unk_0 != 0xff) ? static_cast<signed char>(name->m_string.m_unk_0) : name->m_string.m_unk_4;
    if (len <= 1)
        return false;

    as_value method;
    if (!get_member(*name, &method))
        return false;

    as_environment env(m_smart_ptr_proxy.get_ptr());

    int nargs = 0;
    if (id.m_unk_4) {
        const array<as_value> *args = reinterpret_cast<const array<as_value> *>(id.m_unk_4);
        nargs = args->m_unk_4;
        for (int i = nargs - 1; i >= 0; --i)
            env.m_as_value.push_back(args->m_unk_0[i]);
    }

    as_value self;
    self.m_unk_0 = 0;
    self.m_unk_1 = 5;
    self.m_tu_string = reinterpret_cast<tu_string *>(this);
    add_ref();

    call_method(method, &env, self, nargs, env.m_as_value.m_unk_4 - 1, "???");
    return true;
}

void as_object::clear_refs(hash<as_object *, bool, fixed_size_hash<as_object *> > *visited, as_object *this_ptr)
{
    if (visited->find_index(this) >= 0)
        return;

    visited->set(this, true);

    as_value emptyVal;
    typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
    for (MemberHash::iterator it = m_unk_C.begin(); it != m_unk_C.end(); ++it) {
        if (it->second.m_unk_1 == 5 && it->second.m_tu_string) {
            as_object *obj = reinterpret_cast<as_object *>(it->second.m_tu_string);
            if (obj == this_ptr) {
                it->second.drop_refs();
                it->second.m_unk_1 = 0;
            } else {
                obj->clear_refs(visited, this_ptr);
            }
            continue;
        }
        as_property *prop = it->second.to_property();
        if (prop) {
            if (reinterpret_cast<as_object *>(it->second.get_property_target()) == this_ptr)
                it->second.set_property_target(0);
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
        if (obj == this_ptr) {
            m_as_value.drop_refs();
            m_as_value.m_unk_1 = 0;
        } else {
            obj->clear_refs(visited, this_ptr);
        }
    }
}

void as_object::dump(tu_string &indent)
{
    indent += "  ";
    const char *indStr = (indent.m_unk_0 != 0xff) ? indent.m_unk_1 : indent.m_unk_C;
    std::printf("%s*** object 0x%p ***\n", indStr, this);

    typedef hash<stringi_pointer, as_value, string_pointer_hash_functor<stringi_pointer> > MemberHash;
    for (MemberHash::iterator it = m_unk_C.begin(); it != m_unk_C.end(); ++it) {
        const char *fmt;
        const void *valPtr;
        const char *valStr = 0;

        const tu_string *key = it->first.m_tu_string;
        const char *keyStr = (key->m_unk_0 != 0xff) ? key->m_unk_1 : key->m_unk_C;
        const char *curInd = (indent.m_unk_0 != 0xff) ? indent.m_unk_1 : indent.m_unk_C;

        if (it->second.is_function()) {
            as_object *fnObj = (it->second.m_unk_1 == 5) ? reinterpret_cast<as_object *>(it->second.m_tu_string) : 0;
            if (fnObj && fnObj->is(6)) {
                fmt = "%s%s: <as_s_function 0x%p>\n";
                valPtr = fnObj;
            } else if (fnObj && fnObj->is(7)) {
                fmt = "%s%s: <as_3_function 0x%p>\n";
                valPtr = fnObj;
            } else {
                fmt = "%s%s: <as_c_function 0x%p>\n";
                valPtr = fnObj;
            }
            std::printf(fmt, curInd, keyStr, valPtr);
        } else if (it->second.m_unk_1 == 5) {
            std::printf("%s%s: <as_object 0x%p>\n", curInd, keyStr, it->second.m_tu_string);
        } else {
            valStr = it->second.to_string();
            std::printf("%s%s: %s\n", curInd, keyStr, valStr);
        }
    }

    if (m_proto.get_ptr())
        m_proto->dump(indent);

    int len = (indent.m_unk_0 != 0xff) ? static_cast<signed char>(indent.m_unk_0) : indent.m_unk_4;
    indent.resize(len - 3);
}

}
