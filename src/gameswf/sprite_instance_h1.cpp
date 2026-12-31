// Based on public-domain gameswf (r1714): gameswf_sprite.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/sprite_instance.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/blend_mode.h"
#include "gameswf/character.h"
#include "gameswf/character_def.h"
#include "gameswf/display_object_info.h"
#include "gameswf/effect.h"
#include "gameswf/event_id.h"
#include "gameswf/execute_tag.h"
#include "gameswf/matrix.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/player.h"
#include "gameswf/rect.h"
#include "gameswf/render_handler.h"
#include "gameswf/root.h"
#include "gameswf/sound_handler.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/swf_event.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
#include "globals.h"
#include <cfloat>
#include <cstring>

namespace gameswf {

extern render_handler *s_render_handler;
extern as_value call_method(const as_value &, as_environment *, const as_value &, int, int, const char *);

void sprite_instance::get_bound(rect *bound)
{
    const int n = m_display_list.m_unk_4;
    bound->m_unk_0 = FLT_MAX;
    bound->m_unk_4 = -FLT_MAX;
    bound->m_unk_8 = FLT_MAX;
    bound->m_unk_C = -FLT_MAX;
    if (n == 0)
        return;

    matrix *m = m_matrix;
    character *const *items = reinterpret_cast<character *const *>(m_display_list.m_unk_0);
    for (int i = 0; i < n; ++i) {
        character *ch = items[i];
        if (ch) {
            rect ch_bound;
            ch->get_bound(&ch_bound);
            if (ch_bound.m_unk_4 - ch_bound.m_unk_0 > 0.0f && ch_bound.m_unk_C - ch_bound.m_unk_8 > 0.0f) {
                m->transform(&ch_bound);
                bound->expand_to_rect(ch_bound);
            }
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
    sound_handler *sound = get_sound_handler();
    if (sound && m_movie_definition->m_unk_20 >= 0) {
        typedef void (*PauseFn)(sound_handler *, int, bool);
        PauseFn pause_fn = (*reinterpret_cast<PauseFn **>(sound))[0x38 / 4];
        pause_fn(sound, m_movie_definition->m_unk_20, m_play_state == 0);
    }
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
    smart_ptr<as_object> this_ptr(this);
    const tu_stringi *method_name = id.get_function_name();
    as_value method;
    if (as_object::get_member(*method_name, &method)) {
        int nargs = 0;
        if (id.m_unk_4) {
            const array<as_value> *args = reinterpret_cast<const array<as_value> *>(id.m_unk_4);
            nargs = args->size();
            for (int i = nargs - 1; i >= 0; --i) {
                get_environment()->push((*args)[i]);
            }
        }

        as_value self;
        self.m_unk_0 = 0;
        self.m_unk_1 = 5;
        self.m_tu_string = reinterpret_cast<tu_string *>(this);
        add_ref();

        ::gameswf::call_method(method, get_environment(), self, nargs, get_environment()->m_as_value.size() - 1, method_name->m_string.c_str());
        as_environment *env = get_environment();
        env->m_as_value.resize(env->m_as_value.size() - nargs);
        return true;
    }
    return false;
}

void sprite_instance::display()
{
    if (!m_unk_9B)
        return;

    if (m_custom && m_custom->m_scene_node)
        return;

    update_matrices();

    if (!m_unk_EC)
        advance(1.0f);

    if (m_display_list.m_unk_4 != 0) {
        blend_mode::id mode = static_cast<blend_mode::id>(m_effect->m_unk_0);
        player *p = static_cast<as_object *>(this)->m_smart_ptr_proxy.get_ptr();
        if (!mode || p->m_unk_98.size() != 0) {
            m_display_list.display();
        } else {
            p->m_unk_98.push_back(mode);
            if (s_render_handler)
                s_render_handler->set_blend_mode(mode);
            m_display_list.display();
            p = static_cast<as_object *>(this)->m_smart_ptr_proxy.get_ptr();
            p->m_unk_98.resize(p->m_unk_98.size() - 1);
            if (s_render_handler)
                s_render_handler->set_blend_mode(static_cast<blend_mode::id>(0));
        }
    }

    if (m_custom && m_custom->m_unk_60)
        do_display_callback();
}

void sprite_instance::advance(float delta_time)
{
    if (!m_unk_EC) {
        construct();
        event_id load_evt;
        load_evt.m_unk_0 = 10; // LOAD
        on_event(load_evt);
    }

    if (!m_unk_9B && m_unk_EC)
        return;

    m_unk_9D = m_unk_CC.size() > 0;
    do_mouse_drag();

    int loop_guard = 0;
    while (m_unk_CC.size() > 0) {
        array<action_buffer *> batch;
        batch.resize(m_unk_CC.size());
        for (int i = 0; i < batch.size(); ++i)
            batch[i] = m_unk_CC[i];
        m_unk_CC.resize(0);
        execute_actions(get_environment(), batch);
        if (loop_guard == 11) {
            log_msg("stop recursive loop gotoAndPlay/gotoAndStop (more than 10)");
            break;
        }
        ++loop_guard;
    }

    if (m_play_state == 0) {
        const bool was_dirty = m_unk_9D;
        m_unk_9D = (m_movie_definition->get_frame_count() > 1) || was_dirty;
        const short prev_frame = static_cast<short>(m_current_frame);
        if (m_unk_EC) {
            ++m_current_frame;
            if (static_cast<short>(m_current_frame) >= m_movie_definition->get_frame_count())
                m_current_frame = 0;
            if (prev_frame != static_cast<short>(m_current_frame)) {
                if (m_current_frame == 0 && m_movie_definition->get_frame_count() > 1) {
                    array<execute_tag *> *playlist = m_movie_definition->get_playlist(0);
                    array<int> affected;
                    for (int i = 0; i < playlist->size(); ++i) {
                        const int depth = (*playlist)[i]->get_depth_id_of_replace_or_add_tag() >> 16;
                        if (depth != -1)
                            affected.push_back(depth);
                    }
                    if (affected.size() > 0)
                        m_display_list.clear_unaffected(affected);
                    else
                        m_display_list.clear();
                }
                execute_frame_tags(m_current_frame, false);
                m_unk_9D = true;
            }
        }
    }

    if (m_unk_E9) {
        if (m_unk_EC) {
            event_id enter_evt;
            enter_evt.m_unk_0 = 12; // ENTER_FRAME
            on_event(enter_evt);
        }
        m_unk_9D = true;
    }

    do_actions();
    if (m_display_list.advance(delta_time))
        m_unk_9D = true;
    m_unk_EC = true;
}

button_character_instance *sprite_instance::add_display_object(
    unsigned short character_id,
    const tu_string &name,
    const array<swf_event *> &event_handlers,
    int depth,
    bool replace_if_depth_is_occupied,
    const cxform *color_transform,
    const matrix *mat,
    const effect *eff,
    float ratio,
    unsigned short clip_depth)
{
    character_def *cdef = reinterpret_cast<character_def *>(m_movie_definition->get_character_def(character_id));
    if (!cdef) {
        log_error("sprite::add_display_object(): unknown cid = %d\n", character_id);
        return 0;
    }

    character *existing = reinterpret_cast<character *>(m_display_list.get_character_at_depth(depth));
    if (existing && character_id == existing->m_unk_96 && existing->m_tu_string &&
        (existing->m_tu_string == &name || std::strcmp(name.c_str(), existing->m_tu_string->c_str()) == 0)) {
        move_display_object(depth, color_transform, mat, eff, ratio, clip_depth);
        return 0;
    }

    smart_ptr<character> ch = cdef->create_character_instance(this, character_id);
    if (!ch.get_ptr())
        return 0;
    ch->set_name(name);

    for (int i = 0; i < event_handlers.size(); ++i) {
        const tu_stringi *handler_name = reinterpret_cast<const event_id *>(event_handlers[i])->get_function_name();
        ch->set_member(*handler_name, event_handlers[i]->m_as_value);
    }

    m_display_list.add_display_object(ch.get_ptr(), depth, replace_if_depth_is_occupied, color_transform, mat, eff, ratio, clip_depth);
    event_id init_evt;
    init_evt.m_unk_0 = 0x13;
    ch->on_event(init_evt);
    return reinterpret_cast<button_character_instance *>(ch.get_ptr());
}

const char *sprite_instance::get_variable(const char *path_to_var) const
{
    array<with_stack_entry> empty_with_stack;
    tu_string path(path_to_var);
    static as_value val;
    val = const_cast<sprite_instance *>(this)->get_environment()->get_variable(path, empty_with_stack, 0);
    return val.to_string();
}

namespace {
const char *const kEventHandlerNames[8] = {
    "onKeyPress",
    "onRelease",
    "onDragOver",
    "onDragOut",
    "onPress",
    "onReleaseOutside",
    "onRollout",
    "onRollover",
};
} // namespace

void sprite_instance::notify_set_member(const tu_stringi &name, const as_value &)
{
    if (std::strcmp(name.m_string.c_str(), "onEnterFrame") == 0) {
        m_unk_E9 = true;
        notify_need_advance();
        return;
    }
    if (std::strncmp(name.m_string.c_str(), "on", 2) == 0) {
        for (int i = 0; i < 8; ++i) {
            if (tu_string::stricmp(name.m_string.c_str(), kEventHandlerNames[i]) == 0) {
                m_unk_9C = true;
                return;
            }
        }
    }
}

bool sprite_instance::hit_test(float x, float y, bool test_shape)
{
    if (test_shape) {
        if (!m_unk_9B)
            return false;
        point local(0.0f, 0.0f);
        m_matrix->transform_by_inverse(&local, point(x, y));
        character *const *items = reinterpret_cast<character *const *>(m_display_list.m_unk_0);
        for (int i = 0; i < m_display_list.m_unk_4; ++i) {
            character *ch = items[i];
            if (ch && ch->m_unk_9B && ch->hit_test(local.m_unk_0, local.m_unk_4))
                return true;
        }
        return false;
    }

    rect this_bound;
    get_bound(&this_bound);
    character *parent = m_smart_ptr_proxy.get_ptr();
    if (parent)
        parent->get_world_matrix()->transform(&this_bound);

    return x >= this_bound.m_unk_0 && x <= this_bound.m_unk_4 && y >= this_bound.m_unk_8 && y <= this_bound.m_unk_C;
}

bool sprite_instance::hit_test(character *ch)
{
    rect this_bound;
    get_bound(&this_bound);
    character *parent = m_smart_ptr_proxy.get_ptr();
    if (parent)
        parent->get_world_matrix()->transform(&this_bound);

    rect ch_bound;
    ch->get_bound(&ch_bound);
    character *ch_parent = ch->m_smart_ptr_proxy.get_ptr();
    if (ch_parent)
        ch_parent->get_world_matrix()->transform(&ch_bound);

    return !(this_bound.m_unk_4 < ch_bound.m_unk_0 || ch_bound.m_unk_4 < this_bound.m_unk_0 ||
             this_bound.m_unk_C < ch_bound.m_unk_8 || ch_bound.m_unk_C < this_bound.m_unk_8);
}

} // namespace gameswf
