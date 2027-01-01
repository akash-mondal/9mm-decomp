// Based on public-domain gameswf (tu-testbed): as_color.cpp
#include "gameswf/as_color.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/cast_to.h"
#include "gameswf/character.h"
#include "gameswf/cxform.h"
#include "gameswf/fn_call.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include <math.h>

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

as_color::~as_color()
{
}

bool as_color::is(int class_id) const
{
    if (class_id == 0x11)
        return true;
    return class_id == 0;
}

static inline float checkRange(float val)
{
    if (!(val >= -3.40282347e+38f && val <= 3.40282347e+38f))
        return 0.0f;
    return val;
}

void as_color_gettransform(const fn_call &fn)
{
    as_color *obj = cast_to<as_color>(fn.m_as_object);
    if (obj == NULL)
        return;
    if (obj->m_unk_38 == NULL)
        return;

    cxform transform = *obj->m_unk_38->m_unk_48;
    unsigned char r = static_cast<unsigned char>(ceilf(transform.m_unk_0 * 255.0f));
    unsigned char g = static_cast<unsigned char>(ceilf(transform.m_unk_8 * 255.0f));
    unsigned char b = static_cast<unsigned char>(ceilf(transform.m_unk_10 * 255.0f));
    unsigned char a = static_cast<unsigned char>(ceilf(transform.m_unk_18 * 255.0f));

    as_object *tobj = new (static_cast<swf::MemHint>(0)) as_object(fn.m_as_environment->get_player());
    tobj->set_member("ra", as_value(r / 255.0f * 100.0f)); // percent
    tobj->set_member("rb", as_value(r));
    tobj->set_member("ga", as_value(g / 255.0f * 100.0f)); // percent
    tobj->set_member("gb", as_value(g));
    tobj->set_member("ba", as_value(b / 255.0f * 100.0f)); // percent
    tobj->set_member("bb", as_value(b));
    tobj->set_member("aa", as_value(a / 255.0f * 100.0f)); // percent
    tobj->set_member("ab", as_value(a));

    fn.m_unk_0->set_as_object(tobj);
}

void as_color_settransform(const fn_call &fn)
{
    if (fn.m_unk_10 < 1)
        return;

    as_color *obj = cast_to<as_color>(read_again(fn.m_as_object));
    if (obj == NULL || obj->m_unk_38 == NULL)
        return;

    as_object *tobj = fn.arg(0).to_object();
    if (tobj) {
        cxform transform = obj->m_cxform;
        as_value v;

        if (tobj->get_member("ra", &v)) {
            transform.m_unk_0 = checkRange(v.to_float() / 100.0f * transform.m_unk_0);
        } else if (tobj->get_member("rb", &v)) {
            transform.m_unk_0 = checkRange(v.to_float() / 255.0f);
        }

        if (tobj->get_member("ga", &v)) {
            transform.m_unk_8 = checkRange(v.to_float() / 100.0f * transform.m_unk_8);
        } else if (tobj->get_member("gb", &v)) {
            transform.m_unk_8 = checkRange(v.to_float() / 255.0f);
        }

        if (tobj->get_member("ba", &v)) {
            transform.m_unk_10 = checkRange(v.to_float() / 100.0f * transform.m_unk_10);
        } else if (tobj->get_member("bb", &v)) {
            transform.m_unk_10 = checkRange(v.to_float() / 255.0f);
        }

        if (tobj->get_member("aa", &v)) {
            transform.m_unk_18 = checkRange(v.to_float() / 100.0f * transform.m_unk_18);
        } else if (tobj->get_member("ab", &v)) {
            transform.m_unk_18 = checkRange(v.to_float() / 255.0f);
        }

        obj->m_unk_38->set_cxform(transform);
    }
}

}
