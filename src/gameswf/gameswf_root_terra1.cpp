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
    return s_render_handler->get_orientation() == 0
        || s_render_handler->get_orientation() == 2;
}

void root::set_display_bounds(int x0, int y0, int w, int h, scale_mode mode)
{
    bool portrait = is_portrait();
    const rect &frame = m_unk_C.m_traits_info->m_rect;
    float scale_x, scale_y;
    if (portrait) {
        scale_x = w / ((frame.m_unk_4 - frame.m_unk_0) / 20.0f);
        scale_y = h / ((frame.m_unk_C - frame.m_unk_8) / 20.0f);
    } else {
        scale_x = w / ((frame.m_unk_C - frame.m_unk_8) / 20.0f);
        scale_y = h / ((frame.m_unk_4 - frame.m_unk_0) / 20.0f);
    }

    // keep the proportions
    float aspect = scale_y / scale_x;
    switch (mode) {
    case 1:
        if (aspect >= 1.0f) {
            int dw = static_cast<int>(w * aspect) - w;
            x0 -= dw / 2;
            w += dw;
        } else {
            int dh = static_cast<int>(h / aspect) - h;
            y0 -= dh / 2;
            h += dh;
        }
        break;
    case 2:
        if (aspect >= 1.0f) {
            int dh = static_cast<int>(h / aspect) - h;
            y0 -= dh / 2;
            h += dh;
        } else {
            int dw = static_cast<int>(w * aspect) - w;
            x0 -= dw / 2;
            w += dw;
        }
        break;
    }

    if (m_unk_24 != x0 || m_unk_28 != y0 || m_unk_2C != w || m_unk_30 != h) {
        m_unk_24 = x0;
        m_unk_28 = y0;
        m_unk_2C = w;
        m_unk_30 = h;

        if (portrait) {
            scale_x = m_unk_2C / ((frame.m_unk_4 - frame.m_unk_0) / 20.0f);
            scale_y = m_unk_30 / ((frame.m_unk_C - frame.m_unk_8) / 20.0f);
        } else {
            scale_x = m_unk_2C / ((frame.m_unk_C - frame.m_unk_8) / 20.0f);
            scale_y = m_unk_30 / ((frame.m_unk_4 - frame.m_unk_0) / 20.0f);
        }
        m_pixel_scale = fmax(scale_x, scale_y);

        // tell the scripts which part of the movie can be seen
        if (m_smart_ptr_proxy != NULL) {
            point top_left(0.0f, 0.0f);
            point bottom_right(static_cast<float>(m_unk_14) + static_cast<float>(m_unk_1C),
                               static_cast<float>(m_unk_18) + static_cast<float>(m_unk_20));
            screen_to_logical(top_left);
            screen_to_logical(bottom_right);

            as_object *viewport = new (static_cast<swf::MemHint>(0)) as_object(m_smart_ptr_proxy.get_ptr());
            viewport->set_member("xMin", as_value(top_left.m_unk_0));
            viewport->set_member("yMin", as_value(top_left.m_unk_4));
            viewport->set_member("xMax", as_value(bottom_right.m_unk_0));
            viewport->set_member("yMax", as_value(bottom_right.m_unk_4));
            as_value viewport_value(viewport);
            m_smart_ptr_proxy->m_global->set_member("Viewport", viewport_value);
        }
    }
}

} // namespace gameswf
