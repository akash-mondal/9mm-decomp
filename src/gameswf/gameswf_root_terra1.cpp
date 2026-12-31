// Based on public-domain gameswf (tu-testbed): gameswf_root.cpp
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/player.h"
#include "gameswf/point.h"
#include "gameswf/rect.h"
#include "gameswf/render_handler.h"
#include "gameswf/root.h"
#include "gameswf/weak_ptr.h"
#include "functions.h"
#include "globals.h"
#include <math.h>

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

static inline bool is_portrait()
{
    return !s_render_handler
        || s_render_handler->get_orientation() == 0
        || s_render_handler->get_orientation() == 2;
}

void root::set_display_bounds(int x0, int y0, int w, int h, scale_mode mode)
{
    const rect &frame = m_unk_C.m_traits_info->m_rect;
    bool portrait = is_portrait();
    float frame_w = frame.m_unk_4 - frame.m_unk_0;
    float frame_h = frame.m_unk_C - frame.m_unk_8;
    float scale_x, scale_y;
    if (portrait) {
        scale_x = w / (frame_w / 20.0f);
        scale_y = h / (frame_h / 20.0f);
    } else {
        scale_x = w / (frame_h / 20.0f);
        scale_y = h / (frame_w / 20.0f);
    }

    float aspect = scale_y / scale_x;
    if ((mode == 1 && aspect < 1.0f) || (mode == 2 && aspect >= 1.0f)) {
        int dh = static_cast<int>(h / aspect) - h;
        y0 -= dh / 2;
        h += dh;
    } else if (mode == 1 || mode == 2) {
        int dw = static_cast<int>(w * aspect) - w;
        x0 -= dw / 2;
        w += dw;
    }

    if (m_unk_24 != x0 || m_unk_28 != y0 || m_unk_2C != w || m_unk_30 != h) {
        m_unk_24 = x0;
        m_unk_28 = y0;
        m_unk_2C = w;
        m_unk_30 = h;

        const rect &f2 = m_unk_C.m_traits_info->m_rect;
        float fw = f2.m_unk_4 - f2.m_unk_0;
        float fh = f2.m_unk_C - f2.m_unk_8;
        if (portrait) {
            scale_x = m_unk_2C / (fw / 20.0f);
            scale_y = m_unk_30 / (fh / 20.0f);
        } else {
            scale_x = m_unk_2C / (fh / 20.0f);
            scale_y = m_unk_30 / (fw / 20.0f);
        }
        m_pixel_scale = fmax(scale_x, scale_y);

        player *p = reinterpret_cast<weak_ptr<player> *>(&m_smart_ptr_proxy)->get_ptr();
        if (p) {
            point top_left(0.0f, 0.0f);
            point bottom_right(static_cast<float>(m_unk_14) + static_cast<float>(m_unk_1C),
                               static_cast<float>(m_unk_18) + static_cast<float>(m_unk_20));
            screen_to_logical(top_left);
            screen_to_logical(bottom_right);

            as_object *viewport = new (static_cast<swf::MemHint>(0)) as_object(p);
            viewport->set_member("xMin", as_value(top_left.m_unk_0));
            viewport->set_member("yMin", as_value(top_left.m_unk_4));
            viewport->set_member("xMax", as_value(bottom_right.m_unk_0));
            viewport->set_member("yMax", as_value(bottom_right.m_unk_4));
            p->get_global()->set_member("Viewport", as_value(viewport));
        }
    }
}

} // namespace gameswf
