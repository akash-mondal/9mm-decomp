// Based on public-domain gameswf (tu-testbed): gameswf_as_sprite.cpp
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/canvas.h"
#include "gameswf/fn_call.h"
#include "gameswf/rect.h"
#include "gameswf/rgba.h"
#include "gameswf/root.h"
#include "gameswf/sprite_instance.h"
#include "functions.h"

namespace gameswf {

static inline const as_value &fn_arg(const fn_call &fn, int n)
{
    return fn.m_as_environment->m_as_value[fn.m_unk_14 - n];
}

void sprite_start_drag(const fn_call &fn)
{
    sprite_instance *sprite = static_cast<sprite_instance *>(sprite_getptr(fn));
    bool lock_center = false;
    bool has_bound = false;
    rect bound;

    if (fn.m_unk_10 > 0) {
        lock_center = fn_arg(fn, 0).to_bool();
        int n = 1;
        if (fn.m_unk_10 > n) {
            bound.m_unk_0 = static_cast<float>(fn_arg(fn, n++).to_number());
            bound.m_unk_8 = fn.m_unk_10 > n ? static_cast<float>(fn_arg(fn, n++).to_number()) : -9999.0f * 20.0f;
            bound.m_unk_4 = fn.m_unk_10 > n ? static_cast<float>(fn_arg(fn, n++).to_number()) : 9999.0f * 20.0f;
            bound.m_unk_C = fn.m_unk_10 > n ? static_cast<float>(fn_arg(fn, n).to_number()) : 9999.0f * 20.0f;
            has_bound = true;
        }
    }

    fn.get_root()->start_drag(sprite, lock_center, has_bound, bound);
}

void sprite_begin_fill(const fn_call &fn)
{
    sprite_instance *sprite = static_cast<sprite_instance *>(sprite_getptr(fn));
    canvas *canva = sprite->get_canvas();

    rgba color(0, 0, 0, 255);
    if (fn.m_unk_10 > 0) {
        int rgb = static_cast<int>(fn_arg(fn, 0).to_number());
        color.pad_0[0] = static_cast<unsigned char>((rgb >> 16) & 0xff);
        color.pad_0[1] = static_cast<unsigned char>((rgb >> 8) & 0xff);
        color.pad_0[2] = static_cast<unsigned char>(rgb & 0xff);
        color.pad_0[3] = 255;
    }
    if (fn.m_unk_10 > 1) {
        int alpha = static_cast<int>(fn_arg(fn, 1).to_number());
        if (alpha > 255) alpha = 255;
        else if (alpha < 0) alpha = 0;
        color.pad_0[3] = static_cast<unsigned char>(alpha * 255 / 100);
    }
    canva->begin_fill(color);
}

void sprite_goto_and_play(const fn_call &fn)
{
    sprite_instance *sprite = static_cast<sprite_instance *>(sprite_getptr(fn));
    if (fn.m_unk_10 < 1) {
        log_error("error: sprite_goto_and_play needs one arg\n");
        return;
    }
    const as_value &arg = fn_arg(fn, 0);
    if (arg.is_string() || (arg.m_unk_1 == 2 && arg.get_number() == arg.get_number())) {
        tu_string str;
        if (sprite->goto_frame(arg.to_string(str))) {
            sprite->set_play_state(static_cast<character::play_state>(0));
        }
    }
}

} // namespace gameswf
