#include "gameswf/as_environment.h"
#include "gameswf/character.h"
#include "gameswf/with_stack_entry.h"

namespace gameswf {

enum { CHARACTER_TYPE = 1 };

static FORCE_INLINE character* cast_to_character(as_object* obj)
{
    if (obj == 0)
        return 0;
    character* result = 0;
    if (obj->is(CHARACTER_TYPE))
        result = static_cast<character*>(obj);
    return result;
}

void as_environment::add_frame_barrier()
{
    m_unk_54.push_back(frame_slot());
}

void as_environment::set_target(as_value& target, character* original_target)
{
    if (target.is_string())
    {
        tu_string path = *target.to_tu_string();
        if (path.size() > 0)
        {
            character* tar = cast_to_character(find_target(path.c_str()));
            if (tar != 0)
            {
                set_target(tar);
                return;
            }
        }
        else
        {
            m_unk_50 = original_target;
            return;
        }
    }
    else if (target.is_object())
    {
        character* tar = cast_to_character(find_target(target));
        if (tar != 0)
        {
            set_target(tar);
            return;
        }
    }
}

character* as_environment::get_target() const
{
    return cast_to_character(m_unk_50.get_ptr());
}

void as_environment::set_variable_raw(const tu_string& varname, const as_value& val, const array<with_stack_entry>& with_stack)
{
    for (int i = with_stack.size() - 1; i >= 0; --i)
    {
        as_object* obj = static_cast<as_object*>(with_stack[i].m_ref_counted);
        as_value unused;
        if (obj != 0 && obj->get_member(reinterpret_cast<const tu_stringi&>(varname), &unused))
        {
            obj->set_member(reinterpret_cast<const tu_stringi&>(varname), val);
            return;
        }
    }

    int local_index = find_local(varname, true);
    if (local_index >= 0)
    {
        m_unk_54[local_index].m_as_value = val;
        return;
    }

    if (m_unk_50 != 0)
        m_unk_50->set_member(reinterpret_cast<const tu_stringi&>(varname), val);
    else
        add_local(varname, val);
}

void as_environment::set_local(const tu_string& varname, const as_value& val)
{
    int index = find_local(varname, false);
    if (index < 0)
        add_local(varname, val);
    else
        m_unk_54[index].m_as_value = val;
}

void as_environment::declare_local(const tu_string& varname)
{
    if (find_local(varname, false) < 0)
        add_local(varname, as_value());
}

void as_environment::add_local(const tu_string& varname, const as_value& val) throw()
{
    m_unk_54.push_back(frame_slot(varname, val));
}

bool as_environment::set_member(const tu_stringi& name, const as_value& val)
{
    if (m_unk_50 != 0)
        return m_unk_50->set_member(name, val);
    return false;
}

bool as_environment::get_member(const tu_stringi& name, as_value* val)
{
    if (m_unk_50 != 0)
        return m_unk_50->get_member(name, val);
    return false;
}

int as_environment::find_local(const tu_string& varname, bool ignore_barrier) const
{
    for (int i = m_unk_54.size() - 1; i >= 0; i--)
    {
        const frame_slot& slot = m_unk_54[i];
        if (slot.m_name.length() == 0 && ignore_barrier == false)
            return -1;
        else if (slot.m_name == varname)
            return i;
    }
    return -1;
}

bool as_environment::parse_path(const tu_string& var_path, tu_string* path, tu_string* var)
{
    const char* colon = strrchr(var_path.c_str(), ':');
    if (colon != 0)
    {
        *var = colon + 1;
        if (colon > var_path.c_str() + 1 && *(colon - 1) == '/')
            --colon;
        *path = var_path;
        path->resize(int(colon - var_path.c_str()));
        return true;
    }

    colon = strrchr(var_path.c_str(), '.');
    if (colon != 0)
    {
        *var = colon + 1;
        *path = var_path;
        path->resize(int(colon - var_path.c_str()));
        return true;
    }
    return false;
}

as_object* as_environment::find_target(const as_value& target) const
{
    if (m_unk_50 != 0)
        return m_unk_50->find_target(target);
    return 0;
}

void as_environment::set_target(character* target) throw()
{
    m_unk_50 = target;
}

as_value as_environment::pop()
{
    as_value result = m_as_value[m_as_value.size() - 1];
    m_as_value.resize(m_as_value.size() - 1);
    return result;
}

}
