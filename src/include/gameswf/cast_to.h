#pragma once
#include "gameswf/as_c_function.h"
#include "gameswf/as_function.h"
#include "gameswf/as_object.h"
#include "gameswf/as_s_function.h"
#include "gameswf/character.h"
#include "gameswf/sprite_instance.h"

namespace gameswf {
// the number that is(int) of each class answers to
template<typename T0> struct class_id;
template<> struct class_id<gameswf::character> { enum { value = 1 }; };
template<> struct class_id<gameswf::sprite_instance> { enum { value = 2 }; };
template<> struct class_id<gameswf::as_function> { enum { value = 4 }; };
template<> struct class_id<gameswf::as_c_function> { enum { value = 5 }; };
template<> struct class_id<gameswf::as_s_function> { enum { value = 6 }; };
template<> struct class_id<gameswf::as_3_function> { enum { value = 7 }; };
template<> struct class_id<gameswf::as_color> { enum { value = 0x11 }; };

// from gameswf: the object as T0, NULL when it is of another class
template<typename T0> FORCE_INLINE T0 *cast_to(gameswf::as_object *object)
{
    if (object)
        return object->is(class_id<T0>::value) ? static_cast<T0 *>(object) : NULL;
    return NULL;
}
}
