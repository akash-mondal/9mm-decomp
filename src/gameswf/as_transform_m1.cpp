// gameswf/as_transform_m1.cpp
#include "gameswf/as_transform.h"
#include "gameswf/as_color_transform.h"
#include "gameswf/as_matrix.h"
#include "gameswf/as_value.h"
#include "gameswf/character.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {

unsigned int get_standard_member(const tu_stringi &);

enum {
    CLASS_AS_MATRIX = 0x1a,
    CLASS_AS_COLOR_TRANSFORM = 0x1c
};

enum {
    M_MATRIX = 0x2a,
    M_CONCATENATED_MATRIX = 0x2b,
    M_COLOR_TRANSFORM = 0x2c,
    M_CONCATENATED_COLOR_TRANSFORM = 0x2d
};

static FORCE_INLINE character *get_target(as_transform *transform)
{
    if (transform->m_smart_ptr_proxy.m_player && !transform->m_smart_ptr_proxy.m_unk_0->is_alive()) {
        transform->m_smart_ptr_proxy.proxy().set_ref(NULL);
        transform->m_smart_ptr_proxy.m_player = NULL;
    }
    return transform->m_smart_ptr_proxy.m_player;
}

bool as_transform::set_member(const tu_stringi &name, const as_value &val)
{
    const int member = get_standard_member(name);
    switch (member) {
    case M_COLOR_TRANSFORM:
        if (val.m_unk_1 == 5) {
            as_color_transform *object = reinterpret_cast<as_color_transform *>(val.m_tu_string);
            if (object && object->is(CLASS_AS_COLOR_TRANSFORM)) {
                as_object::set_member(name, val);
                get_target(this)->set_cxform(object->m_cxform);
            }
        }
        return true;
    case M_MATRIX:
        if (val.m_unk_1 == 5) {
            as_matrix *object = reinterpret_cast<as_matrix *>(val.m_tu_string);
            if (object && object->is(CLASS_AS_MATRIX)) {
                as_object::set_member(name, val);
                get_target(this)->set_matrix(object->m_matrix);
            }
        }
        return true;
    case M_CONCATENATED_MATRIX:
    case M_CONCATENATED_COLOR_TRANSFORM:
        return true;
    default:
        return as_object::set_member(name, val);
    }
}

}
