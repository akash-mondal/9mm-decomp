// gameswf/as_environment_m1.cpp
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/with_stack_entry.h"

extern "C" int fn_00410447(const gameswf::tu_stringi &);

namespace gameswf {

static inline player *getEnvPlayer(const smart_ptr_proxy &proxy)
{
    if (proxy.m_player && !proxy.m_weak_proxy->m_unk_4) {
        const_cast<smart_ptr_proxy &>(proxy).set_ref(0);
        const_cast<smart_ptr_proxy &>(proxy).m_player = 0;
    }
    return reinterpret_cast<player *>(proxy.m_player);
}

static inline void clearValueRef(as_value &val, hash<as_object *, bool, fixed_size_hash<as_object *> > *visited, as_object *this_ptr)
{
    if (val.m_unk_1 == 5 && val.m_tu_string) {
        as_object *obj = reinterpret_cast<as_object *>(val.m_tu_string);
        if (obj == this_ptr) {
            val.drop_refs();
            val.m_unk_1 = 0;
        } else {
            obj->clear_refs(visited, this_ptr);
        }
    }
}

void as_environment::clear_refs(hash<as_object *, bool, fixed_size_hash<as_object *> > *visited, as_object *this_ptr)
{
    if (m_unk_50.get_ptr() == this_ptr)
        m_unk_50 = 0;

    int localCount = m_unk_54.m_unk_4;
    for (int i = 0; i < localCount; ++i)
        clearValueRef(m_unk_54.m_unk_0[i].m_as_value, visited, this_ptr);

    int stackCount = m_as_value.m_unk_4;
    for (int i = 0; i < stackCount; ++i)
        clearValueRef(m_as_value.m_unk_0[i], visited, this_ptr);

    for (int i = 0; i < 4; ++i)
        clearValueRef(m_unk_10[i], visited, this_ptr);

    int localRegCount = m_unk_40.m_unk_4;
    for (int i = 0; i < localRegCount; ++i)
        clearValueRef(m_unk_40.m_unk_0[i], visited, this_ptr);
}

int as_environment::set_variable(const tu_string &varname, const as_value &val, const array<with_stack_entry> &with_stack)
{
    as_object *target = m_unk_50.get_ptr();
    if (target)
        target->is(1);

    tu_string path;
    tu_string var;
    if (parse_path(varname, &path, &var)) {
        const char *pathStr = (path.m_unk_0 != 0xff) ? path.m_unk_1 : path.m_unk_C;
        as_object *found = m_unk_50.get_ptr() ? m_unk_50->find_target(pathStr) : 0;
        if (found && found->is(1)) {
            tu_string varCopy(var);
            found->set_member(*reinterpret_cast<const tu_stringi *>(&varCopy), val);
        }
    } else {
        set_variable_raw(varname, val, with_stack);
    }
    return 0;
}

as_value as_environment::get_variable_raw(const tu_string &varname, const array<with_stack_entry> &with_stack, int *hint) const
{
    as_value val;

    for (int i = with_stack.m_unk_4 - 1; i >= 0; --i) {
        as_object *obj = reinterpret_cast<as_object *>(with_stack.m_unk_0[i].m_ref_counted);
        if (obj && obj->get_member(*reinterpret_cast<const tu_stringi *>(&varname), &val)) {
            if (hint)
                *hint = i;
            return val;
        }
    }

    int localIndex = find_local(varname, true);
    if (localIndex >= 0)
        return m_unk_54.m_unk_0[localIndex].m_as_value;

    if (m_unk_50.get_ptr() && m_unk_50->get_member(*reinterpret_cast<const tu_stringi *>(&varname), &val))
        return val;

    int memberId = fn_00410447(*reinterpret_cast<const tu_stringi *>(&varname));
    switch (memberId) {
    case 0x21: {
        as_object *target = m_unk_50.get_ptr();
        as_object *charTarget = (target && target->is(1)) ? target : 0;
        val.set_as_object(charTarget);
        return val;
    }
    case 0x22:
        val.set_as_object(getEnvPlayer(m_smart_ptr_proxy)->get_global());
        return val;
    case 0x23:
    case 0x24:
        val.set_as_object(reinterpret_cast<as_object *>(get_root()->get_root_movie()));
        return val;
    case 0x3b:
        val.set_as_object(getEnvPlayer(m_smart_ptr_proxy)->get_stage());
        return val;
    default:
        break;
    }

    if (getEnvPlayer(m_smart_ptr_proxy)->get_global()->get_member(*reinterpret_cast<const tu_stringi *>(&varname), &val))
        return val;

    (void)hint;
    return val;
}

as_value as_environment::get_variable(const tu_string &varname, const array<with_stack_entry> &with_stack, int *hint) const
{
    as_object *target = m_unk_50.get_ptr();
    if (target)
        target->is(1);

    tu_string path;
    tu_string var;
    if (parse_path(varname, &path, &var)) {
        const char *pathStr = (path.m_unk_0 != 0xff) ? path.m_unk_1 : path.m_unk_C;
        as_object *found = m_unk_50.get_ptr() ? m_unk_50->find_target(pathStr) : 0;
        if (found) {
            as_value val;
            tu_string varCopy(var);
            found->get_member(*reinterpret_cast<const tu_stringi *>(&varCopy), &val);
            return val;
        }
        found = getEnvPlayer(m_smart_ptr_proxy)->get_global()->find_target(pathStr);
        if (found) {
            as_value val;
            tu_string varCopy(var);
            found->get_member(*reinterpret_cast<const tu_stringi *>(&varCopy), &val);
            return val;
        }
        return as_value();
    }

    return get_variable_raw(varname, with_stack, hint);
}

}
