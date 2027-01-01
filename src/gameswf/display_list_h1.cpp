// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/display_list.h"
#include "gameswf/display_object_info.h"
#include "gameswf/character.h"
#include "gameswf/cxform.h"
#include "gameswf/effect.h"
#include "gameswf/event_id.h"
#include "gameswf/matrix.h"
#include "gameswf/player.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"

namespace gameswf {

static inline array<display_object_info> &as_array(display_list *self)
{
    return *reinterpret_cast<array<display_object_info> *>(self);
}

template<> void weak_ptr<player>::check_proxy() const;

bool display_list::advance(float delta_time)
{
    array<display_object_info> &list = as_array(this);
    bool result = false;
    if (list.size() > 0) {
        player *p = static_cast<as_object *>(list[0].m_character)->m_smart_ptr_proxy.get_ptr();
        array<smart_ptr<character> > &pl = p->m_unk_1C;
        int n = list.size();
        for (int i = n - 1; i >= 0; --i) {
            character *tmp = list[i].m_character;
            pl.push_back(tmp);
        }

        result = false;
        for (int k = 0; k < n; ++k) {
            character *ch = pl.back().get_ptr();
            if (ch && ch->m_unk_9D) {
                ch->advance(delta_time);
                result = result | ch->m_unk_9D;
            }
            pl.resize(pl.size() - 1);
        }
    }
    return result;
}

void display_list::remove(int index)
{
    array<display_object_info> &list = as_array(this);
    character *ch = list[index].m_character;

    ch->clear_display_objects();
    ch->on_event(event_id(static_cast<event_id::id_code>(0x15), 0)); // KILLFOCUS
    ch->on_event(event_id(static_cast<event_id::id_code>(3), 0));  // UNLOAD
    ch->m_unk_90 = 0;

    remove_keypress_listener(ch);

    smart_ptr<character> hold(ch);
    stringi_pointer key;
    key.m_tu_string = const_cast<tu_string *>(ch->m_tu_string);
    m_unk_10.erase(key);

    reinterpret_cast<smart_ptr<character> &>(list[index].m_character) = NULL;
    list.remove(index);

    if (ch->m_unk_4 <= 2) {
        static_cast<as_object *>(ch)->m_smart_ptr_proxy.get_ptr()->notify_unused_instance(ch);
    }
}

void display_list::replace_display_object(character *ch, int depth,
    const cxform *color_xform, const matrix *mat, const effect *fx,
    float ratio, unsigned short clip_depth)
{
    array<display_object_info> &list = as_array(this);
    int size = list.size();
    int index = find_display_index(depth);
    if (index < 0 || index >= size) {
        add_display_object(ch, depth, true, color_xform, mat, fx, ratio, clip_depth);
        return;
    }

    character *old_ch = list[index].m_character;

    matrix old_matrix = *old_ch->m_matrix;
    cxform old_cxform = *old_ch->m_unk_48;
    effect old_effect = *old_ch->m_effect;

    matrix *keep_matrix = (old_ch->m_custom && old_ch->m_matrix == &old_ch->m_custom->m_matrix) ? &old_matrix : old_ch->m_matrix;
    const cxform *keep_cxform = (old_ch->m_custom && old_ch->m_unk_48 == reinterpret_cast<const cxform *>(&old_ch->m_custom->m_unk_0)) ? &old_cxform : old_ch->m_unk_48;
    const effect *keep_effect;



    keep_effect = old_ch->m_custom && old_ch->m_effect == reinterpret_cast<const effect *>(&old_ch->m_custom->m_unk_38) ? &old_effect : old_ch->m_effect;

    add_display_object(ch, depth, true, color_xform, mat, fx, ratio, clip_depth);

    if (!color_xform) {
        if (keep_cxform == &old_cxform) {
            ch->set_cxform(*keep_cxform);
        } else if (keep_cxform != ch->m_unk_48) {
            ch->m_unk_48 = keep_cxform;
            ch->m_unk_9A = true;
        }
    }
    if (!mat) {
        if (keep_matrix == &old_matrix) {
            ch->set_matrix(*keep_matrix);
        } else if (ch->m_matrix != keep_matrix) {
            ch->m_matrix = const_cast<matrix *>(keep_matrix);
            ch->m_unk_99 = true;
        }
    }
    if (!fx) {
        if (keep_effect == &old_effect) {
            ch->set_effect(*keep_effect);
        } else if (keep_effect != ch->m_effect) {
            ch->m_effect = keep_effect;
        }
    }
}


} // namespace gameswf
