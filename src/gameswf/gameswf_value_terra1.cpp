// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Based on public-domain gameswf (r1714): gameswf_value.cpp
#include "gameswf/as_value.h"
#include "gameswf/as_object.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"

namespace gameswf {

bool as_value::get_member(const tu_string &name, as_value *val)
{
    switch (m_unk_1) {
    case 3:
    case 4: {
        tu_string tmp(name);
        return get_builtin(static_cast<builtin_object>(4), *reinterpret_cast<const tu_stringi *>(&tmp), val);
    }
    case 2: {
        tu_string tmp(name);
        return get_builtin(static_cast<builtin_object>(2), *reinterpret_cast<const tu_stringi *>(&tmp), val);
    }
    case 1: {
        tu_string tmp(name);
        return get_builtin(static_cast<builtin_object>(3), *reinterpret_cast<const tu_stringi *>(&tmp), val);
    }
    case 5:
        if (m_object != 0) {
            return m_object->get_member(*reinterpret_cast<const tu_stringi *>(&name), val);
        }
        return false;
    default:
        return false;
    }
}

}
