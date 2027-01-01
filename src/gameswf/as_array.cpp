// gameswf/as_array.cpp
#include "gameswf/as_array.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/player.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/weak_ptr.h"
#include <cstdlib>

extern "C" void fn_003d3405(const gameswf::fn_call &);

namespace gameswf {

template<> void weak_ptr<player>::check_proxy() const;

extern bool get_builtin(builtin_object, const tu_stringi &, as_value *);
template<> template<> void array<as_value>::push_back<int>(const int &) throw();

as_array::~as_array()
{
}

bool as_array::is(int class_id) const
{
    if (class_id == 0x10)
        return true;
    return class_id == 0;
}

void as_array::pop(as_value *out)
{
    *out = m_unk_4C[m_unk_4C.size() - 1];
    m_unk_4C.pop_back();
}

static inline bool is_index_name(const tu_stringi &name)
{
    for (const char *p = name.m_string; *p; ++p) {
        if (*p < '0' || *p > '9')
            return false;
    }
    return true;
}

bool as_array::get_member(const tu_stringi &name, as_value *out)
{
    if (get_builtin(BUILTIN_OBJECT_7, name, out)) {
        if (out->m_unk_1 == 6)
            out->set_property_target(this);
        return true;
    }

    if (as_object::get_member(name, out))
        return true;

    if (!is_index_name(name))
        return false;
    return get_member(std::atoi(name.m_string.c_str()), out) && true;
}

bool as_array::set_member(const tu_stringi &name, const as_value &value)
{
    for (const char *p = name.m_string; *p; ++p) {
        if (*p < '0' || *p > '9')
            return as_object::set_member(name, value);
    }

    if (set_member(std::atoi(name.m_string.c_str()), value))
        return true;
    return as_object::set_member(name, value);
}

const char *as_array::to_string()
{
    m_tu_string = "";
    const int size = m_unk_4C.size();
    as_value value;
    for (int i = 0; i < size; ++i) {
        m_tu_string += m_unk_4C[i].to_string();
        if (i < size - 1)
            m_tu_string += ",";
    }
    return m_tu_string.c_str();
}

void as_array::this_alive()
{
    player *p = m_smart_ptr_proxy.get_ptr();
    if (m_unk_34 == p->m_unk_30)
        return;

    as_object::this_alive();
    const int size = m_unk_4C.size();
    for (int i = 0; i < size; ++i) {
        as_value &value = m_unk_4C[i];
        if (value.m_unk_1 == 5 && value.m_tu_string) {
            as_object *obj = reinterpret_cast<as_object *>(value.m_tu_string);
            player *currentPlayer = m_smart_ptr_proxy.get_ptr();
            if (obj->m_unk_34 != currentPlayer->m_unk_30)
                obj->this_alive();
        }
    }
}

void as_array::clear_refs(hash<as_object *, bool, fixed_size_hash<as_object *> > *visited, as_object *this_ptr)
{
    if (visited->find_index(this) < 0) {
        for (int i = 0; i < m_unk_4C.size(); ++i) {
            as_value &value = m_unk_4C[i];
            if (value.m_unk_1 == 5 && value.m_tu_string) {
                as_object *obj = reinterpret_cast<as_object *>(value.m_tu_string);
                obj->clear_refs(visited, this_ptr);
            }
        }
        as_object::clear_refs(visited, this_ptr);
    }
}

bool as_array::get_member(int index, as_value *out)
{
    if (index >= 0 && index < m_unk_4C.size()) {
        *out = m_unk_4C[index];
        return true;
    }
    return false;
}

bool as_array::set_member(int index, const as_value &value)
{
    if (index < 0)
        return false;

    if (index >= m_unk_4C.size())
        m_unk_4C.resize(index + 1);

    m_unk_4C[index] = value;
    return true;
}

void as_array::enumerate(as_environment *env) throw()
{
    as_object::enumerate(env);
    const int size = m_unk_4C.size();
    for (int i = 0; i < size; ++i)
        reinterpret_cast<array<as_value> *>(env)->push_back(static_cast<int>(i));
}

as_array::as_array(player *p)
    : as_object(p)
{
    as_value ctor;
    ctor.set_as_c_function(fn_003d3405);
    set_ctor(ctor);
}

}
