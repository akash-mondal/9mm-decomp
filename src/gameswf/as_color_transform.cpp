#include "gameswf/as_color_transform.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {

extern "C" int fn_003d79db(const tu_stringi &name);

as_color_transform::~as_color_transform()
{
}

bool as_color_transform::is(int class_id) const
{
    if (class_id == 0x1c)
        return true;
    return class_id == 0;
}

bool as_color_transform::get_member(const tu_stringi &name, as_value *val)
{
    switch (fn_003d79db(name)) {
    case 1:
        val->set_double(m_cxform.m_unk_0);
        return true;
    case 2:
        val->set_double(m_cxform.m_unk_8);
        return true;
    case 3:
        val->set_double(m_cxform.m_unk_10);
        return true;
    case 4:
        val->set_double(m_cxform.m_unk_18);
        return true;
    case 5:
        val->set_double(m_cxform.m_unk_4);
        return true;
    case 6:
        val->set_double(m_cxform.m_unk_C);
        return true;
    case 7:
        val->set_double(m_cxform.m_unk_14);
        return true;
    case 8:
        val->set_double(m_cxform.m_unk_1C);
        return true;
    case 9:
        val->drop_refs();
        val->m_unk_1 = 0;
        return true;
    default:
        break;
    }
    return as_object::get_member(name, val);
}

as_color_transform::as_color_transform(player *player, const cxform *cxform)
    : as_object(player), m_cxform()
{
    if (cxform)
        m_cxform = *cxform;
}

}
