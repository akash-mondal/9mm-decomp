// gameswf r1714 (public domain, Thatcher Ulrich / Vitaly Alexeev)
#include "gameswf/sprite_instance.h"
#include "gameswf/action_buffer.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/event_id.h"
#include "gameswf/execute_tag.h"
#include "gameswf/matrix.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/rect.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {

void execute_actions(as_environment *env, const array<action_buffer *> &action_list);
void log_msg(const char *fmt, ...);
as_value call_method(const as_value &method, as_environment *env, const as_value &this_ptr,
                     int nargs, int first_arg_bottom_index, const char *name);

bool sprite_instance::on_event(const event_id &id)
{
    smart_ptr<as_object> this_ptr(this);

    const tu_stringi *method_name = id.get_function_name();
    as_value method;
    if (as_object::get_member(*method_name, &method)) {
        int nargs = 0;
        array<as_value> *args = reinterpret_cast<array<as_value> *>(id.m_unk_4);
        if (args) {
            nargs = args->size();
            for (int i = nargs - 1; i >= 0; --i) {
                get_environment()->push((*args)[i]);
            }
        }

        int top = get_environment()->m_as_value.size();
        as_value this_val(this);
        gameswf::call_method(method, get_environment(), this_val, nargs, top - 1, method_name->m_string.c_str());

        as_environment *env = get_environment();
        env->m_as_value.resize(env->m_as_value.size() - nargs);
        return true;
    }
    return false;
}

bool sprite_instance::hit_test(character *ch)
{
    rect this_bound;
    get_bound(&this_bound);
    character *parent = m_smart_ptr_proxy.get_ptr();
    if (parent != 0) {
        parent->get_world_matrix()->transform(&this_bound);
    }

    rect ch_bound;
    ch->get_bound(&ch_bound);
    if (ch->m_smart_ptr_proxy.get_ptr() != 0) {
        ch->m_smart_ptr_proxy.get_ptr()->get_world_matrix()->transform(&ch_bound);
    }

    return !(ch_bound.m_unk_4 > this_bound.m_unk_C ||
             this_bound.m_unk_4 > ch_bound.m_unk_C ||
             ch_bound.m_unk_0 > this_bound.m_unk_8 ||
             this_bound.m_unk_0 > ch_bound.m_unk_8);
}

void sprite_instance::advance(float delta_time)
{
    if (!m_unk_EC) {
        construct();
        on_event(event_id(static_cast<event_id::id_code>(0x0a), 0));
    }
    if (!m_unk_9B && m_unk_EC) {
        return;
    }
    m_unk_9D = m_unk_CC.size() > 0;
    do_mouse_drag();

    int count = 0;
    while (m_unk_CC.size() > 0) {
        action_buffer *stack_buf[32];
        memset(stack_buf, 0, sizeof(stack_buf));
        array<action_buffer *> actions;
        actions.m_unk_0 = stack_buf;
        actions.m_unk_4 = 0;
        actions.m_unk_8 = 32;
        actions.m_unk_C = 1;
        actions.resize(m_unk_CC.size());
        for (int i = 0; i < actions.size(); ++i) {
            actions[i] = m_unk_CC[i];
        }
        m_unk_CC.resize(0);
        execute_actions(get_environment(), actions);
        if (count == 11) {
            log_msg("stop recursive loop gotoAndPlay/gotoAndStop (more than 10)");
            break;
        }
        ++count;
    }

    if (m_play_state == 0) {
        m_unk_9D = m_unk_9D || m_movie_definition->get_frame_count() > 1;
        unsigned short prev_frame = m_current_frame;
        if (m_unk_EC) {
            ++m_current_frame;
            if (static_cast<short>(m_current_frame) >= m_movie_definition->get_frame_count()) {
                m_current_frame = 0;
            }
        }
        if (m_current_frame != prev_frame) {
            if (m_current_frame == 0 && m_movie_definition->get_frame_count() > 1) {
                const array<execute_tag *> &playlist = *m_movie_definition->get_playlist(0);
                array<int> affected_depths;
                for (int i = 0; i < playlist.size(); ++i) {
                    int depth = playlist[i]->get_depth_id_of_replace_or_add_tag() >> 16;
                    if (depth != -1) {
                        affected_depths.push_back(depth);
                    }
                }
                if (affected_depths.size() > 0) {
                    m_display_list.clear_unaffected(affected_depths);
                } else {
                    m_display_list.clear();
                }
            }
            execute_frame_tags(static_cast<short>(m_current_frame), false);
            m_unk_9D = true;
        }
    }

    if (m_unk_E9) {
        if (m_unk_EC) {
            on_event(event_id(static_cast<event_id::id_code>(0x0c), 0));
        }
        m_unk_9D = true;
    }

    do_actions();

    if (m_display_list.advance(delta_time)) {
        m_unk_9D = true;
    }
    m_unk_EC = true;
}

}
