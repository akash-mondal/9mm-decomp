// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/root.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/character.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/player.h"
#include "gameswf/point.h"
#include "gameswf/rect.h"
#include "gameswf/render_handler.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
#include "globals.h"

namespace gameswf {

extern render_handler *s_render_handler;

void character::notify_need_advance()
{
    character *node = this;
    while (true) {
        node->m_unk_9D = true;
        if (!node->m_smart_ptr_proxy.get_ptr())
            break;
        node = node->m_smart_ptr_proxy.get_ptr();
    }
}

void root::set_display_bounds(int x, int y, int w, int h, scale_mode mode)
{
    bool landscape = (s_render_handler->get_orientation() == 0 || s_render_handler->get_orientation() == 2);
    movie_def_impl *def = m_unk_C.get_ptr();
    float frame_w = def->get_width_pixels();
    float frame_h = def->get_height_pixels();

    float ratio_h = landscape ? static_cast<float>(h) / frame_h : static_cast<float>(h) / frame_w;
    float ratio_w = landscape ? static_cast<float>(w) / frame_w : static_cast<float>(w) / frame_h;
    float ratio = ratio_h / ratio_w;

    int new_x = x;
    int new_y = y;
    int new_w = w;
    int new_h = h;

    int mode_value = static_cast<int>(mode);
    bool crop_height = false;
    bool crop_width = false;
    if (mode_value == 1) {
        if (ratio < 1.0f) {
            crop_height = true;
        } else {
            crop_width = true;
        }
    } else if (mode_value == 2) {
        if (ratio >= 1.0f) {
            crop_height = true;
        } else {
            crop_width = true;
        }
    }

    if (crop_height) {
        new_h = static_cast<int>(static_cast<float>(h) / ratio);
        new_y = y - (new_h - h) / 2;
    } else if (crop_width) {
        int width_delta = static_cast<int>(static_cast<float>(w) * ratio) - w;
        new_w = static_cast<int>(static_cast<float>(w) * ratio);
        new_x = x - width_delta / 2;
    }

    if (new_x == m_unk_24 && new_y == m_unk_28 && new_w == m_unk_2C && new_h == m_unk_30)
        return;

    m_unk_24 = new_x;
    m_unk_28 = new_y;
    m_unk_2C = new_w;
    m_unk_30 = new_h;

    float px_w = landscape ? static_cast<float>(new_w) / frame_w : static_cast<float>(new_w) / frame_h;
    float px_h = landscape ? static_cast<float>(new_h) / frame_h : static_cast<float>(new_h) / frame_w;
    m_pixel_scale = (px_w >= px_h) ? px_w : px_h;

    player *pl = reinterpret_cast<weak_ptr<player> *>(&m_smart_ptr_proxy)->get_ptr();
    if (pl) {
        point corner_min(0.0f, 0.0f);
        point corner_max(static_cast<float>(m_unk_14) + static_cast<float>(m_unk_1C),
                         static_cast<float>(m_unk_18) + static_cast<float>(m_unk_20));
        screen_to_logical(corner_min);
        screen_to_logical(corner_max);

        as_object *viewport = new (static_cast<swf::MemHint>(0)) as_object(pl);
        as_value number;
        tu_string kXMin("xMin");
        tu_string kYMin("yMin");
        tu_string kXMax("xMax");
        tu_string kYMax("yMax");
        tu_string kViewport("Viewport");
        number.set_double(corner_min.m_unk_0);
        viewport->set_member(*reinterpret_cast<const tu_stringi *>(&kXMin), number);
        number.set_double(corner_min.m_unk_4);
        viewport->set_member(*reinterpret_cast<const tu_stringi *>(&kYMin), number);
        number.set_double(corner_max.m_unk_0);
        viewport->set_member(*reinterpret_cast<const tu_stringi *>(&kXMax), number);
        number.set_double(corner_max.m_unk_4);
        viewport->set_member(*reinterpret_cast<const tu_stringi *>(&kYMax), number);

        as_value viewport_value(viewport);
        pl->get_global()->set_member(*reinterpret_cast<const tu_stringi *>(&kViewport), viewport_value);
    }
}

} // namespace gameswf
