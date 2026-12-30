#include <cstring>
#include "gameswf/as_property.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_string.h"

namespace gameswf {

namespace {

enum ValueType {
    UNDEFINED = 0,
    BOOLEAN = 1,
    NUMBER = 2,
    SHARED_STRING = 3,
    STRING = 4,
    OBJECT = 5,
    PROPERTY = 6
};

}

bool as_value::operator==(const as_value &v) const
{
    switch (m_unk_1) {
    case UNDEFINED:
        return v.m_unk_1 == UNDEFINED || (v.m_unk_1 == OBJECT && v.m_object == NULL);

    case SHARED_STRING:
        switch (v.m_unk_1) {
        case BOOLEAN:
            return to_number() == v.to_number();
        case NUMBER:
            return to_number() == v.get_number();
        case SHARED_STRING: {
            const tu_string &other = *v.m_tu_string;
            return *m_tu_string == other;
        }
        case STRING:
            return *m_tu_string == *v.m_tu_string;
        default:
            return false;
        }

    case STRING:
        switch (v.m_unk_1) {
        case BOOLEAN:
            return to_number() == v.to_number();
        case NUMBER:
            return to_number() == v.get_number();
        case SHARED_STRING: {
            const tu_string &other = *v.m_tu_string;
            return *m_tu_string == other;
        }
        case STRING:
            return *m_tu_string == *v.m_tu_string;
        default:
            return false;
        }

    case NUMBER:
        switch (v.m_unk_1) {
        case BOOLEAN:
            return get_number() == v.to_number();
        case NUMBER:
            return get_number() == v.get_number();
        case SHARED_STRING:
            return get_number() == v.to_number();
        case STRING:
            return get_number() == v.to_number();
        default:
            return false;
        }

    case BOOLEAN:
        switch (v.m_unk_1) {
        case BOOLEAN:
            return m_bool == v.m_bool;
        case NUMBER:
            return m_bool == v.to_bool();
        case SHARED_STRING:
            return v.to_number() == to_number();
        case STRING:
            return v.to_number() == to_number();
        default:
            return false;
        }

    case OBJECT:
        return (v.m_unk_1 == OBJECT && m_object == v.m_object) || (m_object == NULL && v.m_unk_1 == UNDEFINED);

    case PROPERTY: {
        as_value value;
        m_as_property->get(m_property_target, &value);
        return value == v;
    }

    default:
        return false;
    }
}

}
