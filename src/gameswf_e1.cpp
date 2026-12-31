// gameswf_e1.cpp
#include "gameswf/as_array.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_listener.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/fn_call.h"
#include "gameswf/listener.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

enum {
    AS_VALUE_TYPE_OBJECT = 5,
    AS_CLASS_ARRAY = 0x10,
    AS_CLASS_LISTENER = 0x1e
};

static as_array *cast_to_array(as_object *object)
{
    if (!object)
        return 0;
    return object->is(AS_CLASS_ARRAY) ? static_cast<as_array *>(object) : 0;
}

void as_broadcaster_initialize(const fn_call &fn);

int as_broadcast_removelistener(const fn_call &fn)
{
    as_value listeners;
    if (fn.m_as_object->get_member("_listeners", &listeners)
        && listeners.m_unk_1 == AS_VALUE_TYPE_OBJECT
        && listeners.m_tu_string
        && reinterpret_cast<as_object *>(listeners.m_tu_string)->is(AS_CLASS_LISTENER)) {
        as_listener *broadcaster = reinterpret_cast<as_listener *>(listeners.m_tu_string);
        as_value &arg = fn.m_as_environment->m_as_value[fn.m_unk_14];
        as_object *target = 0;
        if (arg.m_unk_1 == AS_VALUE_TYPE_OBJECT)
            target = reinterpret_cast<as_object *>(arg.m_tu_string);
        broadcaster->m_listener.remove(target);
    }
    return 0;
}

int as_broadcast_addlistener(const fn_call &fn)
{
    as_value listeners;
    if (fn.m_as_object->get_member("_listeners", &listeners)
        && listeners.m_unk_1 == AS_VALUE_TYPE_OBJECT
        && listeners.m_tu_string
        && reinterpret_cast<as_object *>(listeners.m_tu_string)->is(AS_CLASS_LISTENER)) {
        as_listener *broadcaster = reinterpret_cast<as_listener *>(listeners.m_tu_string);
        as_value &arg = fn.m_as_environment->m_as_value[fn.m_unk_14];
        if (arg.m_unk_1 == AS_VALUE_TYPE_OBJECT) {
            as_object *target = reinterpret_cast<as_object *>(arg.m_tu_string);
            if (target)
                broadcaster->m_listener.add(target);
        }
    }
    return 0;
}

as_object *broadcaster_init(player *player)
{
    as_object *broadcaster = new (swf::MEM_HINT_0) as_object(player);
    as_value initialize;
    initialize.set_as_c_function(as_broadcaster_initialize);
    broadcaster->builtin_member("initialize", initialize);
    return broadcaster;
}

void as_global_boolean_ctor(const fn_call &fn)
{
    if (fn.m_unk_10 == 1)
        fn.m_unk_0->set_bool(fn.m_as_environment->m_as_value[fn.m_unk_14].to_bool());
    else
        fn.m_unk_0->set_bool(false);
}

void as_boolean_to_string(const fn_call &fn)
{
    fn.m_unk_0->set_string(fn.m_unk_8->to_bool() ? "true" : "false");
}

void as_boolean_valueof(const fn_call &fn)
{
}

void as_array_length(const fn_call &fn)
{
    as_array *array = cast_to_array(fn.m_as_object);
    fn.m_unk_0->set_double(array->m_unk_4C.size());
}

void as_array_tostring(const fn_call &fn)
{
    as_array *array = cast_to_array(fn.m_as_object);
    tu_string result(array->to_string());
    fn.m_unk_0->set_tu_string(result);
}

void as_array_push(const fn_call &fn)
{
    as_array *array = cast_to_array(fn.m_as_object);

    for (int i = 0; i < fn.m_unk_10; ++i)
        array->m_unk_4C.push_back(fn.m_as_environment->m_as_value[fn.m_unk_14 - i]);
    fn.m_unk_0->set_double(array->m_unk_4C.size());
}

void as_array_reverse(const fn_call &fn)
{
    as_array *array = cast_to_array(fn.m_as_object);

    as_value value;
    const int size = array->m_unk_4C.size();
    for (int i = 0; i < size / 2; ++i) {
        value = array->m_unk_4C[i];
        array->m_unk_4C[i] = array->m_unk_4C[size - 1 - i];
        array->m_unk_4C[size - 1 - i] = value;
    }
}

void as_array_shift(const fn_call &fn)
{
    as_array *array = cast_to_array(fn.m_as_object);

    as_value value;
    array->get_member(0, &value);
    array->m_unk_4C.remove(0);
    *fn.m_unk_0 = value;
}

void as_array_unshift(const fn_call &fn)
{
    as_array *array = cast_to_array(fn.m_as_object);

    gameswf::array<as_value> old_array(array->m_unk_4C);
    array->m_unk_4C.resize(0);

    for (int i = 0; i < fn.m_unk_10; ++i)
        array->m_unk_4C.push_back(fn.m_as_environment->m_as_value[fn.m_unk_14 - i]);
    for (int i = 0; i < old_array.size(); ++i)
        array->m_unk_4C.push_back(old_array[i]);
    fn.m_unk_0->set_double(array->m_unk_4C.size());
}

}
