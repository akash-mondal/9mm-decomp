// Based on public-domain gameswf (tu-testbed): gameswf_dlist.cpp
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/display_list.h"
#include "gameswf/display_object_info.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/tu_string.h"
#include "functions.h"
#include <cstdio>
#include <cstring>

namespace gameswf {

static inline array<display_object_info> &dlist_arr(display_list *self)
{
    return *reinterpret_cast<array<display_object_info> *>(self);
}

int display_list::find_display_index(int depth)
{
    array<display_object_info> &list = dlist_arr(this);
    int size = list.size();
    if (size == 0) return 0;

    int jump = size >> 1;
    int index = jump;
    for (;;) {
        jump >>= 1;
        if (jump < 1) jump = 1;

        int cur = list[index].m_character->m_unk_94;
        if (cur < depth) {
            if (index == size - 1) {
                index = size;
                break;
            }
            index += jump;
        } else if (depth < cur) {
            if (index == 0 || depth > list[index - 1].m_character->m_unk_94) {
                break;
            }
            index -= jump;
        } else {
            for (;;) {
                if (index == 0 || list[index - 1].m_character->m_unk_94 < depth) {
                    break;
                }
                index--;
            }
            break;
        }
    }
    return index;
}

int display_list::get_highest_depth()
{
    array<display_object_info> &list = dlist_arr(this);
    int depth = 16383;
    for (int i = 0, n = list.size(); i < n; i++) {
        character *ch = list[i].m_character;
        if (ch->m_unk_94 > depth) {
            depth = ch->m_unk_94;
        }
    }
    return depth + 1;
}

void display_list::clear_refs(hash<as_object *, bool, fixed_size_hash<as_object *> > *visited, as_object *this_ptr)
{
    array<display_object_info> &list = dlist_arr(this);
    for (int i = 0, n = list.size(); i < n; i++) {
        character *ch = list[i].m_character;
        if (ch) {
            ch->clear_refs(visited, this_ptr);
        }
    }
}

void display_list::dump(tu_string &tabs)
{
    array<display_object_info> &list = dlist_arr(this);
    tabs += "  ";
    std::printf("%s*** displaylist ***\n", tabs.c_str());
    for (int i = 0, n = list.size(); i < n; i++) {
        character *ch = list[i].m_character;
        const tu_string &nm = *ch->m_tu_string;
        if (nm.length() > 0) {
            std::printf("%s%s\n", tabs.c_str(), nm.c_str());
        } else {
            std::printf("%s<noname>\n", tabs.c_str());
        }
    }
    tabs.resize(tabs.length() - 2);
}

void display_list::swap_characters(character *ch1, character *ch2)
{
    if (ch1 == ch2) return;
    array<smart_ptr<character> > &list = *reinterpret_cast<array<smart_ptr<character> > *>(this);
    int size = list.size();
    unsigned int i1 = -1;
    for (int i = 0; i < size; i++) {
        if (list[i].get_ptr() == ch1) {
            i1 = i;
            break;
        }
    }
    int i2 = -1;
    for (int i = 0; i < size; i++) {
        if (list[i].get_ptr() == ch2) {
            i2 = i;
            break;
        }
    }
    if (i1 >= 0 && i2 >= 0) {
        smart_ptr<character> tmp;
        tmp = list[i2];
        list[i2] = list[i1];
        list[i1] = tmp;
    }
}

void display_list::move_display_object(int depth, const cxform *color_xform, const matrix *mat, const effect *fx, float ratio, unsigned short clip_depth)
{
    (void)clip_depth;
    array<display_object_info> &list = dlist_arr(this);
    int size = list.size();
    if (size <= 0) {
        log_error("error: move_display_object() -- no objects on display list\n");
        return;
    }
    int index = find_display_index(depth);
    if (index < 0 || index >= size) return;

    character *ch = list[index].m_character;
    if (ch->m_unk_94 != depth) {
        log_error("error: move_display_object() -- no object at depth %d\n", depth);
        return;
    }
    if (!ch->get_accept_anim_moves()) return;
    if (color_xform && ch->m_unk_48 != color_xform) {
        ch->m_unk_48 = color_xform;
        ch->m_unk_9A = true;
    }
    if (mat && ch->m_matrix != mat) {
        ch->m_matrix = const_cast<matrix *>(mat);
        ch->m_unk_99 = true;
    }
    if (fx && ch->m_effect != fx) ch->m_effect = fx;
    *reinterpret_cast<float *>(&ch->m_unk_90) = ratio;
}

character *display_list::get_character_by_name(const tu_string &name)
{
    array<display_object_info> &list = dlist_arr(this);
    for (int i = 0, n = list.size(); i < n; i++) {
        character *ch = list[i].m_character;
        if (*ch->m_tu_string == name.c_str()) {
            return ch;
        }
    }
    return 0;
}

as_object *display_list::get_character_at_depth(int depth)
{
    array<display_object_info> &list = dlist_arr(this);
    int index = find_display_index(depth);
    if (index >= 0 && index < list.size()) {
        character *ch = list[index].m_character;
        if (ch->m_unk_94 == depth) {
            return ch;
        }
    }
    return 0;
}

} // namespace gameswf

namespace gameswf {
void display_list::remove(int index)
{
	display_object_info&	di = dlist_arr(this)[index];
	smart_ptr<character> &mc = reinterpret_cast<smart_ptr<character> &>(di.m_character);

	mc->clear_display_objects();

	mc->on_event(event_id::id_code(0x15));
	mc->on_event(event_id::id_code(0xb));
	mc->m_unk_94 = 0;

	remove_keypress_listener(mc.get_ptr());

	stringi_pointer key;
	smart_ptr<character> keep(mc);
	key.m_tu_string = const_cast<tu_string *>(mc->m_tu_string);
	m_unk_10.erase(key);
	mc.set_ref(NULL);
	dlist_arr(this).remove(index);
}
}
