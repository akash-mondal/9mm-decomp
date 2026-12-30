// gameswf/as_color_transform_m1.cpp
#include "gameswf/as_color_transform.h"
#include "gameswf/as_value.h"
#include "gameswf/cxform.h"

extern "C" int fn_003d79db(const gameswf::tu_stringi &);

namespace gameswf {

static inline float checkRange(float val)
{
    if (!(val >= -3.40282347e+38f && val <= 3.40282347e+38f))
        return 0.0f;
    return val;
}

bool as_color_transform::set_member(const tu_stringi &name, const as_value &val)
{
    switch (fn_003d79db(name)) {
    case 1:
        m_cxform.m_unk_0 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case 2:
        m_cxform.m_unk_8 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case 3:
        m_cxform.m_unk_10 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case 4:
        m_cxform.m_unk_18 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case 5:
        m_cxform.m_unk_4 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case 6:
        m_cxform.m_unk_C = checkRange(static_cast<float>(val.to_number()));
        return true;
    case 7:
        m_cxform.m_unk_14 = checkRange(static_cast<float>(val.to_number()));
        return true;
    case 8:
        m_cxform.m_unk_1C = checkRange(static_cast<float>(val.to_number()));
        return true;
    case 9: {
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
