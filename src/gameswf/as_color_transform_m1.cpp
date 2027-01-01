// Based on public-domain gameswf (tu-testbed): as_color_transform.cpp
#include "gameswf/as_color_transform.h"
#include "gameswf/as_color_transform_member.h"
#include "gameswf/as_value.h"
#include "gameswf/cxform.h"
#include "gameswf/hash.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {

static hash<tu_stringi, as_color_transform_member, stringi_hash_functor<tu_stringi> > s_color_transform_member_map;

static as_color_transform_member get_color_transform_member(const tu_stringi &name)
{
    if (s_color_transform_member_map.size() == 0) {
        s_color_transform_member_map.set_capacity(static_cast<int>(AS_COLOR_TRANSFORM_MEMBER_COUNT));

        s_color_transform_member_map.add("redMultiplier", redMultiplier);
        s_color_transform_member_map.add("greenMultiplier", greenMultiplier);
        s_color_transform_member_map.add("blueMultiplier", blueMultiplier);
        s_color_transform_member_map.add("alphaMultiplier", alphaMultiplier);
        s_color_transform_member_map.add("redOffset", redOffset);
        s_color_transform_member_map.add("greenOffset", greenOffset);
        s_color_transform_member_map.add("blueOffset", blueOffset);
        s_color_transform_member_map.add("alphaOffset", alphaOffset);
        s_color_transform_member_map.add("rgb", rgb);
    }

    as_color_transform_member result = invalidMember;
    s_color_transform_member_map.get(name, &result);
    return result;
}

static inline float checkRange(float val)
{
    if (!(val >= -3.40282347e+38f && val <= 3.40282347e+38f))
        return 0.0f;
    return val;
}

bool as_color_transform::get_member(const tu_stringi &name, as_value *val)
{
    switch (get_color_transform_member(name)) {
    case alphaOffset:
        val->set_double(m_cxform.m_unk_1C);
        return true;
    case blueOffset:
        val->set_double(m_cxform.m_unk_14);
        return true;
    case greenOffset:
        val->set_double(m_cxform.m_unk_C);
        return true;
    case redOffset:
        val->set_double(m_cxform.m_unk_4);
        return true;
    case alphaMultiplier:
        val->set_double(m_cxform.m_unk_18);
        return true;
    case blueMultiplier:
        val->set_double(m_cxform.m_unk_10);
        return true;
    case greenMultiplier:
        val->set_double(m_cxform.m_unk_8);
        return true;
    case redMultiplier:
        val->set_double(m_cxform.m_unk_0);
        return true;
    case rgb:
        val->drop_refs();
        val->m_unk_1 = 0;
        return true;
    default:
        break;
    }
    return as_object::get_member(name, val);
}

bool as_color_transform::set_member(const tu_stringi &name, const as_value &val)
{
    switch (get_color_transform_member(name)) {
    case alphaOffset:
        m_cxform.m_unk_1C = checkRange(static_cast<float>(val.to_number()));
        return true;
    case blueOffset:
        m_cxform.m_unk_14 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case greenOffset:
        m_cxform.m_unk_C = checkRange(static_cast<float>(val.to_number()));
        return true;
    case redOffset:
        m_cxform.m_unk_4 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case alphaMultiplier:
        m_cxform.m_unk_18 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case blueMultiplier:
        m_cxform.m_unk_10 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case greenMultiplier:
        m_cxform.m_unk_8 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case redMultiplier:
        m_cxform.m_unk_0 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case rgb: {
        int rgb = static_cast<int>(val.to_number());
        m_cxform.m_unk_0 = 0.0f;
        m_cxform.m_unk_8 = 0.0f;
        m_cxform.m_unk_10 = 0.0f;
        m_cxform.m_unk_18 = 0.0f;
        m_cxform.m_unk_4 = checkRange(static_cast<float>((rgb >> 16) & 0xff));
        m_cxform.m_unk_C = checkRange(static_cast<float>((rgb >> 8) & 0xff));
        m_cxform.m_unk_14 = checkRange(static_cast<float>(rgb & 0xff));
        m_cxform.m_unk_1C = 255.0f;
        return true;
    }
    default:
        return as_object::set_member(name, val);
    }
}

as_color_transform::as_color_transform(player *player, const cxform *cxform)
    : as_object(player), m_cxform()
{
    if (cxform)
        m_cxform = *cxform;
}

}
