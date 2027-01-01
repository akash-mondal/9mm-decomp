#include "gameswf/sprite_instance.h"
#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/action_buffer.h"
#include "gameswf/cxform.h"
#include "gameswf/effect.h"
#include "gameswf/matrix.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_string.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/array.h"
#include "gameswf/as_environment.h"
#include "gameswf/blend_mode.h"
#include "gameswf/character_def.h"
#include "gameswf/display_object_info.h"
#include "gameswf/event_id.h"
#include "gameswf/execute_tag.h"
#include "gameswf/player.h"
#include "gameswf/rect.h"
#include "gameswf/render_handler.h"
#include "gameswf/root.h"
#include "gameswf/sound_handler.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/swf_event.h"
#include <cfloat>
#include <cstring>
#include "gameswf/movie_def_impl.h"
#include "gameswf/smart_ptr_proxy.h"


void gameswf::sprite_instance::remove_display_object(int value, int value2)
{
    m_display_list.remove_display_object(value, value2);
}

gameswf::character::play_state gameswf::sprite_instance::get_play_state() const
{
    return static_cast<gameswf::character::play_state>(m_play_state);
}

void gameswf::sprite_instance::clear_display_objects()
{
    m_display_list.clear();
}

int gameswf::sprite_instance::get_highest_depth()
{
    return m_display_list.get_highest_depth();
}

void gameswf::sprite_instance::remove_display_object(gameswf::character *a_character)
{
    m_display_list.remove_display_object(a_character);
}

void gameswf::sprite_instance::move_display_object(int value, const gameswf::cxform *a_cxform, const gameswf::matrix *a_matrix, const gameswf::effect *a_effect, float value2, unsigned short value3)
{
    m_display_list.move_display_object(value, a_cxform, a_matrix, a_effect, value2, value3);
}

void gameswf::sprite_instance::stop_drag()
{
    m_root->stop_drag();
}

void gameswf::sprite_instance::add_action_buffer(gameswf::action_buffer *a_action_buffer)
{
    m_unk_BC.push_back(a_action_buffer);
}

bool gameswf::sprite_instance::can_handle_mouse_event()
{
    if (!is_enabled()) {
        return 0;
    }
    if (!m_unk_9C) {
        return sprite_can_handle_mouse_event_callback(this);
    }
    return 1;
}

bool gameswf::sprite_instance::goto_labeled_frame(const gameswf::tu_stringi &a_tu_stringi)
{
    int number = -1;
    gameswf::movie_definition_sub *a_movie_definition_sub = m_movie_definition;
    if (!a_movie_definition_sub->get_labeled_frame(a_tu_stringi, &number)) {
        return 0;
    }
    goto_frame(number);
    return 1;
}

gameswf::tu_string gameswf::sprite_instance::call_method(const char *text, gameswf::as_value *a_as_value, int value)
{
    return gameswf::call_method(get_environment(), this, text, a_as_value, value);
}


void gameswf::sprite_instance::set_fps(float value)
{
    m_root->set_frame_rate(value);
}

void gameswf::sprite_instance::do_actions(const gameswf::array<gameswf::action_buffer *> &a_array)
{
    int i;
    for (i = 0; i < a_array.m_unk_4; i = i + 1) {
        gameswf::as_environment *a_as_environment = get_environment();
        a_array.m_unk_0[i]->execute(a_as_environment);
    }
}

void gameswf::sprite_instance::construct()
{
    if (!m_unk_EB) {
        m_movie_definition->instanciate_registered_class(this);
        m_display_list.construct();
        m_unk_EB = 1;
    }
}

void gameswf::sprite_instance::remove_display_object(const gameswf::tu_string &a_tu_string)
{
    gameswf::character *ch = m_display_list.get_character_by_name(a_tu_string);
    if (ch) {
        remove_display_object(static_cast<unsigned int>(ch->m_unk_94), ch->m_unk_38);
    }
}

// Based on public-domain gameswf (r1714): gameswf_sprite.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc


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

    for (int i = 0; i < n; ++i) {
        character *ch = reinterpret_cast<character *const *>(m_display_list.m_unk_0)[i];
        if (ch) {
            rect ch_bound;
            ch->get_bound(&ch_bound);
            if (ch_bound.m_unk_4 - ch_bound.m_unk_0 > 0.0f && ch_bound.m_unk_C - ch_bound.m_unk_8 > 0.0f) {
                m_matrix->transform(&ch_bound);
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
    const bool isFlag3 = target_frame_number > frame_count - 1 || target_frame_number < 0 || target_frame_number == static_cast<short>(m_current_frame);
    if (isFlag3) {
        m_play_state = 1; // STOP
        return false;
    }

    m_unk_CC = m_unk_BC;
    m_unk_BC.clear();

    if (target_frame_number < static_cast<short>(m_current_frame)) {
        for (int f = static_cast<short>(m_current_frame); f > target_frame_number; --f) {
            execute_frame_tags_reverse(f);
        }
    } else if (target_frame_number > static_cast<short>(m_current_frame)) {
        for (int f = static_cast<short>(m_current_frame) + 1; f < target_frame_number; ++f) {
            execute_frame_tags(f, true);
        }
    }

    m_unk_BC.clear();
    execute_frame_tags(target_frame_number, false);

    m_current_frame = static_cast<unsigned short>(target_frame_number);
    m_play_state = 1; // STOP

    m_unk_CC.append(m_unk_BC);
    m_unk_BC.clear();
    notify_need_advance();
    return true;
}

bool sprite_instance::on_event(const event_id &id)
{
    smart_ptr<as_object> this_ptr(this);
    const tu_stringi &method_name = *id.get_function_name();
    as_value method;
    if (as_object::get_member(method_name, &method)) {
        int nargs = 0;
        if (id.m_unk_4) {
            nargs = id.m_unk_4->size();
            for (int i = nargs - 1; i >= 0; --i) {
                get_environment()->push((*id.m_unk_4)[i]);
            }
        }

        gameswf::call_method(method, get_environment(), this_ptr.get_ptr(), nargs, get_environment()->get_top_index(), method_name.m_string.c_str());

        get_environment()->drop(nargs);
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
        if (mode && static_cast<as_object *>(this)->m_smart_ptr_proxy.get_ptr()->m_unk_98.size() == 0) {
            static_cast<as_object *>(this)->m_smart_ptr_proxy.get_ptr()->m_unk_98.push_back(mode);
            const blend_mode::id m = mode;
            if (s_render_handler)
                s_render_handler->set_blend_mode(m);
            m_display_list.display();
            player *p = static_cast<as_object *>(this)->m_smart_ptr_proxy.get_ptr();
            p->m_unk_98.resize(p->m_unk_98.size() - 1);
            if (s_render_handler)
                s_render_handler->set_blend_mode(static_cast<blend_mode::id>(0));
        } else {
            m_display_list.display();
        }
    }

    if (m_custom && m_custom->m_unk_60)
        do_display_callback();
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
    if (existing && character_id == existing->m_unk_38 &&         (existing->m_tu_string == &name || std::strcmp(name.c_str(), existing->m_tu_string->c_str()) == 0)) {
        move_display_object(depth, color_transform, mat, eff, ratio, clip_depth);
        return 0;
    }

    smart_ptr<character> ch = cdef->create_character_instance(this, character_id);
    if (!ch.get_ptr())
        return 0;
    ch->set_name(name);

    const int handler_count = event_handlers.size();
    for (int i = 0; i < handler_count; ++i) {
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
            as_value tmp;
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
        for (int i = 0; i < m_display_list.m_unk_4; ++i) {
            character *ch = reinterpret_cast<character *const *>(m_display_list.m_unk_0)[i];
            if (ch) {
                if (ch->m_unk_9B && ch->hit_test(local.m_unk_0, local.m_unk_4))
                    return true;
            }
        }
        return false;
    }
    else {
    rect this_bound;
    get_bound(&this_bound);
    if (m_smart_ptr_proxy.get_ptr())
        m_smart_ptr_proxy.get_ptr()->get_world_matrix()->transform(&this_bound);

    bool inside = true;
    if (this_bound.m_unk_0 > x)
        inside = false;
    else if (x > this_bound.m_unk_4)
        inside = false;
    else if (this_bound.m_unk_8 > y)
        inside = false;
    else
        inside = !(y > this_bound.m_unk_C);
    return inside;
    }
}

bool sprite_instance::hit_test(character *ch)
{
    rect this_bound;
    get_bound(&this_bound);
    if (m_smart_ptr_proxy != NULL) {
        m_smart_ptr_proxy->get_world_matrix()->transform(&this_bound);
    }

    rect ch_bound;
    ch->get_bound(&ch_bound);
    if (ch->m_smart_ptr_proxy.get_ptr() != NULL) {
        ch->m_smart_ptr_proxy->get_world_matrix()->transform(&ch_bound);
    }

    if (ch_bound.m_unk_8 > this_bound.m_unk_C || this_bound.m_unk_8 > ch_bound.m_unk_C || ch_bound.m_unk_0 > this_bound.m_unk_4) {
        return false;
    }
    return !(this_bound.m_unk_0 > ch_bound.m_unk_4);
}

} // namespace gameswf

// Based on public-domain gameswf (r1714): gameswf_sprite.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc


namespace gameswf {

extern sound_handler *get_sound_handler();
extern bool string_to_number(double *result, const char *str);

bool sprite_instance::goto_frame(const tu_string &target_frame_name)
{
    double frame_number;
    if (string_to_number(&frame_number, target_frame_name.c_str())) {
        return goto_frame(static_cast<int>(frame_number) - 1);
    }
    return goto_labeled_frame(reinterpret_cast<const tu_stringi &>(target_frame_name));
}

} // namespace gameswf


int gameswf::sprite_instance::get_file_bytes() const
{
    gameswf::movie_def_impl *a_movie_def_impl = static_cast<gameswf::movie_def_impl *>(m_movie_definition);
    if (a_movie_def_impl) {
        if (a_movie_def_impl->is(8)) {
            return a_movie_def_impl->get_file_bytes();
        }
    }
    return 0;
}

int gameswf::sprite_instance::get_loaded_bytes() const
{
    gameswf::movie_def_impl *a_movie_def_impl = static_cast<gameswf::movie_def_impl *>(m_movie_definition);
    if (a_movie_def_impl) {
        if (a_movie_def_impl->is(8)) {
            return a_movie_def_impl->get_loaded_bytes();
        }
    }
    return 0;
}

void gameswf::sprite_instance::do_init_actions()
{
    if (!m_unk_DC) {
        return;
    }
    add_ref();
    gameswf::array<gameswf::action_buffer *> *a_array = reinterpret_cast<gameswf::array<gameswf::action_buffer *> *>(m_unk_DC);
    gameswf::execute_actions(get_environment(), *a_array);
    reinterpret_cast<gameswf::array<gameswf::action_buffer *> *>(m_unk_DC)->resize(0);
    drop_ref();
}

int gameswf::sprite_instance::call_method_args(const char *text, const char *text2, char *text3)
{
    if (this) {
        add_ref();
    }
    int number = gameswf::call_method_parsed(get_environment(), this, text, text2, text3);
    drop_ref();
    return number;
}

// gameswf r1714 (public domain, Thatcher Ulrich / Vitaly Alexeev)


namespace gameswf {

enum { STACK_ITEMS = 32 }; // more than that goes to the heap

void execute_actions(as_environment *env, const array<action_buffer *> &action_list);
void log_msg(const char *fmt, ...);
as_value call_method(const as_value &method, as_environment *env, const as_value &this_ptr,
                     int nargs, int first_arg_bottom_index, const char *name);

template<typename T> inline bool hIsSetRef(const T &a) { return a ? true : false; }

void sprite_instance::advance(float delta_time)
{
    if (!m_unk_EC) {
        construct();
        on_event(event_id::LOAD);
    }

    if (!m_unk_9B && m_unk_EC) {
        return;
    }

    m_unk_9D = m_unk_CC.size() > 0;
    do_mouse_drag();

    // actions from gotoAndPlay(n) or gotoAndStop(n); they may add new ones
    int loop_count = 0;
    while (m_unk_CC.size() > 0) {
        action_buffer *buffer[STACK_ITEMS];
        memset(buffer, 0, sizeof(buffer));
        array<action_buffer *> stack_actions(buffer, STACK_ITEMS);
        array<action_buffer *> heap_actions;
        array<action_buffer *> &actions = m_unk_CC.size() < STACK_ITEMS ? stack_actions : heap_actions;

        actions.resize(m_unk_CC.size());
        for (int i = 0; i < actions.size(); ++i) {
            actions[i] = m_unk_CC[i];
        }
        m_unk_CC.resize(0);

        execute_actions(get_environment(), actions);
        if (loop_count > 10) {
            log_msg("stop recursive loop gotoAndPlay/gotoAndStop (more than 10)");
            break;
        }
        ++loop_count;
    }

    if (m_play_state == PLAY) {
        m_unk_9D |= m_movie_definition->get_frame_count() > 1;

        const short prev_frame = m_current_frame;
        if (m_unk_EC) {
            ++m_current_frame;
            if (static_cast<short>(m_current_frame) >= m_movie_definition->get_frame_count()) {
                m_current_frame = 0;
            }

            if (static_cast<short>(m_current_frame) != prev_frame) {
                // Flash does not call the remove tags for the first frame
                if (m_current_frame == 0 && m_movie_definition->get_frame_count() > 1) {
                    const array<execute_tag *> &playlist = *m_movie_definition->get_playlist(0);
                    int buffer[STACK_ITEMS];
                    memset(buffer, 0, sizeof(buffer));
                    array<int> stack_depths(buffer, STACK_ITEMS);
                    array<int> heap_depths;
                    array<int> &affected_depths = playlist.size() < STACK_ITEMS ? stack_depths : heap_depths;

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
    }

    if (m_unk_E9) {
        if (m_unk_EC) {
            on_event(event_id::ENTER_FRAME);
        }
        m_unk_9D = true;
    }

    do_actions();

    if (hIsSetRef(m_display_list.advance(delta_time))) {
        m_unk_9D = true;
    }
    m_unk_EC = true;
}

}


bool gameswf::sprite_instance::hit_test(float value, float value2)
{
    return hit_test(value, value2, 1);
}

bool gameswf::sprite_instance::is_enabled() const
{
    if (!m_unk_EA) {
        return false;
    }
    gameswf::character *parent = m_smart_ptr_proxy.get_ptr();
    if (parent == NULL) {
        return true;
    }
    return parent->is_enabled();
}

gameswf::character_def *gameswf::sprite_instance::find_exported_resource(const gameswf::tu_string &a_tu_string)
{
    gameswf::character_def *a_character_def;
    gameswf::movie_definition_sub *a_movie_definition_sub = get_movie_definition();
    if (a_movie_definition_sub && a_movie_definition_sub->is(8)) {
        if ((a_character_def = a_movie_definition_sub->get_exported_resource(a_tu_string))) return a_character_def;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    if (!((gameswf::character*)m_smart_ptr_proxy.m_player)) return 0;
    if (!m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
        return 0;
    }
    return a_character->find_exported_resource(a_tu_string);
}
