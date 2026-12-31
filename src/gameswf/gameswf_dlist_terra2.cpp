// Based on public-domain gameswf (r1714): gameswf_dlist.cpp
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/display_list.h"
#include "gameswf/display_object_info.h"
#include "gameswf/event_id.h"
#include "gameswf/player.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"

namespace gameswf {

as_object *display_list::get_character_by_name_i(const tu_stringi &name)
{
    character *ch = 0;
    stringi_pointer key;
    key.m_tu_string = const_cast<tu_string *>(reinterpret_cast<const tu_string *>(&name));
    m_unk_10.get(key, &ch);
    return ch;
}

void display_list::remove(int index)
{
    array<display_object_info> &list = *reinterpret_cast<array<display_object_info> *>(this);
    display_object_info &di = list[index];
    character *raw = di.m_character;
    raw->clear_display_objects();
    raw->on_event(event_id(static_cast<event_id::id_code>(0x15), 0));
    raw->on_event(event_id(static_cast<event_id::id_code>(0x0b), 0));
    raw->m_unk_94 = 0;
    remove_keypress_listener(raw);

    smart_ptr<character> ch(raw);
    stringi_pointer key;
    key.m_tu_string = const_cast<tu_string *>(raw->m_tu_string);
    m_unk_10.erase(key);

    reinterpret_cast<smart_ptr<character> &>(di.m_character) = 0;
    list.remove(index);

    if (ch->m_unk_4 <= 2) {
        ch->as_object::m_smart_ptr_proxy.get_ptr()->notify_unused_instance(ch.get_ptr());
    }
}

} // namespace gameswf
