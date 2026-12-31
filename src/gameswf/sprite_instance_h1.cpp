// Based on public-domain gameswf (r1714): gameswf_sprite.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/sprite_instance.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/blend_mode.h"
#include "gameswf/character.h"
#include "gameswf/display_object_info.h"
#include "gameswf/effect.h"
#include "gameswf/event_id.h"
#include "gameswf/matrix.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/player.h"
#include "gameswf/rect.h"
#include "gameswf/render_handler.h"
#include "gameswf/root.h"
#include "gameswf/sound_handler.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
#include "globals.h"
#include <cfloat>

namespace gameswf {

extern render_handler *s_render_handler;
extern as_value call_method(const as_value &, as_environment *, const as_value &, int, int, const char *);

void sprite_instance::get_bound(rect *bound)
{
    int n = m_display_list.m_unk_4;
    bound->m_unk_0 = FLT_MAX;
    bound->m_unk_4 = -FLT_MAX;
    bound->m_unk_8 = FLT_MAX;
    bound->m_unk_C = -FLT_MAX;
    if (n == 0)
        return;

    matrix m = *m_matrix;
    const display_object_info *items = reinterpret_cast<const display_object_info *>(m_display_list.m_unk_0);
    for (int i = 0; i < n; ++i) {
        character *ch = items[i].m_character;
        if (ch) {
            rect ch_bound;
            ch->get_bound(&ch_bound);
            m.transform(&ch_bound);
            bound->expand_to_rect(ch_bound);
        }
    }
}

void sprite_instance::set_drag_state(const drag_state &state)
{
    m_root->m_drag_state = state;
    if (state.m_character) {
        state.m_character->notify_need_advance();
    }
}

void sprite_instance::set_play_state(play_state s)
{
    m_play_state = static_cast<char>(s);
    notify_need_advance();
}

bool sprite_instance::goto_frame(int target_frame_number)
{
    int frame_count = m_movie_definition->get_frame_count();
    if (target_frame_number > frame_count - 1 || target_frame_number < 0 || target_frame_number == m_current_frame) {
        m_play_state = 1; // STOP
        return false;
    }

    m_unk_CC = m_unk_BC;
    m_unk_BC.clear();

    if (target_frame_number < m_current_frame) {
        for (int f = m_current_frame; f > target_frame_number; --f) {
            execute_frame_tags_reverse(f);
        }
    } else {
        for (int f = m_current_frame + 1; f < target_frame_number; ++f) {
            execute_frame_tags(f, true);
        }
    }

    m_unk_BC.clear();
    execute_frame_tags(target_frame_number, false);

    m_current_frame = static_cast<unsigned short>(target_frame_number);
    m_play_state = 1; // STOP

    if (m_unk_BC.size() > 0) {
        m_unk_CC.append(m_unk_BC);
    }
    m_unk_BC.clear();
    notify_need_advance();
    return true;
}

bool sprite_instance::on_event(const event_id &id)
{
    const tu_stringi *method_name = id.get_function_name();
    as_value method;
    if (as_object::get_member(*method_name, &method)) {
        smart_ptr<as_object> this_ptr(this);
        int nargs = 0;
        if (id.m_unk_4) {
            const array<as_value> *args = reinterpret_cast<const array<as_value> *>(id.m_unk_4);
            nargs = args->size();
            for (int i = nargs - 1; i >= 0; --i) {
                m_as_environment->push((*args)[i]);
            }
        }

        as_value self;
        self.m_unk_0 = 0;
        self.m_unk_1 = 5;
        self.m_tu_string = reinterpret_cast<tu_string *>(this);
        add_ref();

        ::gameswf::call_method(method, m_as_environment, self, nargs, m_as_environment->m_as_value.size() - 1, "???");
        if (nargs > 0) {
            m_as_environment->m_as_value.resize(m_as_environment->m_as_value.size() - nargs);
        }
        return true;
    }
    return false;
}

void sprite_instance::display()
{
    if (!m_unk_9B)
        return;

    if (m_unk_EC)
        return;
    update_matrices();

    if (!m_unk_E7) {
        advance(1.0f);
    }

    if (m_display_list.m_unk_4 != 0) {
        blend_mode::id mode = static_cast<blend_mode::id>(m_effect->m_unk_0);
        player *p = static_cast<as_object *>(this)->m_smart_ptr_proxy.get_ptr();
        if (!mode || p->m_unk_98.size() != 0) {
            m_display_list.display();
        } else {
            p->m_unk_98.push_back(mode);
            if (s_render_handler) {
                s_render_handler->set_blend_mode(mode);
            }
            m_display_list.display();
            p = static_cast<as_object *>(this)->m_smart_ptr_proxy.get_ptr();
            p->m_unk_98.resize(p->m_unk_98.size() - 1);
            if (s_render_handler) {
                s_render_handler->set_blend_mode(static_cast<blend_mode::id>(0));
            }
        }
    }

    if (m_custom && m_custom->m_unk_60) {
        do_display_callback();
    }
}

} // namespace gameswf
