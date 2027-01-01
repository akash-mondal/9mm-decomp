// Based on public-domain gameswf (tu-testbed): gameswf_player.cpp
#include "gameswf/as_standard_member.h"
#include "gameswf/hash.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {

static hash<tu_stringi, as_standard_member, stringi_hash_functor<tu_stringi> > s_standard_property_map;

as_standard_member get_standard_member(const tu_stringi &name)
{
    if (s_standard_property_map.size() == 0) {
        s_standard_property_map.set_capacity(static_cast<int>(AS_STANDARD_MEMBER_COUNT));

        s_standard_property_map.add("_x", M_X);
        s_standard_property_map.add("_y", M_Y);
        s_standard_property_map.add("_xscale", M_XSCALE);
        s_standard_property_map.add("_yscale", M_YSCALE);
        s_standard_property_map.add("_currentframe", M_CURRENTFRAME);
        s_standard_property_map.add("_totalframes", M_TOTALFRAMES);
        s_standard_property_map.add("_alpha", M_ALPHA);
        s_standard_property_map.add("_visible", M_VISIBLE);
        s_standard_property_map.add("_width", M_WIDTH);
        s_standard_property_map.add("_height", M_HEIGHT);
        s_standard_property_map.add("_rotation", M_ROTATION);
        s_standard_property_map.add("_target", M_TARGET);
        s_standard_property_map.add("_framesloaded", M_FRAMESLOADED);
        s_standard_property_map.add("_name", M_NAME);
        s_standard_property_map.add("_droptarget", M_DROPTARGET);
        s_standard_property_map.add("_url", M_URL);
        s_standard_property_map.add("_highquality", M_HIGHQUALITY);
        s_standard_property_map.add("_focusrect", M_FOCUSRECT);
        s_standard_property_map.add("_soundbuftime", M_SOUNDBUFTIME);
        s_standard_property_map.add("_xmouse", M_XMOUSE);
        s_standard_property_map.add("_ymouse", M_YMOUSE);
        s_standard_property_map.add("_parent", M_PARENT);
        s_standard_property_map.add("text", M_TEXT);
        s_standard_property_map.add("htmlText", M_HTMLTEXT);
        s_standard_property_map.add("textWidth", M_TEXTWIDTH);
        s_standard_property_map.add("textHeight", M_TEXTHEIGHT);
        s_standard_property_map.add("textColor", M_TEXTCOLOR);
        s_standard_property_map.add("border", M_BORDER);
        s_standard_property_map.add("multiline", M_MULTILINE);
        s_standard_property_map.add("wordWrap", M_WORDWRAP);
        s_standard_property_map.add("type", M_TYPE);
        s_standard_property_map.add("backgroundColor", M_BACKGROUNDCOLOR);
        s_standard_property_map.add("_this", M_THIS);
        s_standard_property_map.add("this", MTHIS);
        s_standard_property_map.add("_root", M_ROOT);
        s_standard_property_map.add(".", MDOT);
        s_standard_property_map.add("..", MDOT2);
        s_standard_property_map.add("_level0", M_LEVEL0);
        s_standard_property_map.add("_global", M_GLOBAL);
        s_standard_property_map.add("Stage", M_STAGE);
        s_standard_property_map.add("enabled", M_ENABLED);
        s_standard_property_map.add("transform", M_TRANSFORM);
        s_standard_property_map.add("matrix", M_MATRIX);
        s_standard_property_map.add("concatenatedMatrix", M_CONCATENATEDMATRIX);
        s_standard_property_map.add("colorTransform", M_COLORTRANSFORM);
        s_standard_property_map.add("concatenatedColorTransform", M_CONCATENATEDCOLORTRANSFORM);
    }

    as_standard_member result = M_INVALID_MEMBER;
    s_standard_property_map.get(name, &result);
    return result;
}

}
