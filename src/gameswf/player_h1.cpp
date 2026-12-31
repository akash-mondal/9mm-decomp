// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Based on public-domain gameswf (r1714): gameswf_player.cpp

#include "gameswf/player.h"
#include "gameswf/character.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/generic_character.h"
#include "gameswf/hash.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/tu_string.h"
#include "functions.h"

namespace gameswf {

void player::notify_unused_instance(character *ch)
{
    m_unk_95 = true;
    ch->detach_weak_proxy();
    switch (ch->m_unk_98) {
    case 3: {
        generic_character *obj = ch->is(3) ? static_cast<generic_character *>(ch) : NULL;
        reinterpret_cast<smart_ptr<character_def> &>(obj->m_character_def) = NULL;
        m_unk_BC.push_back(ch);
        break;
    }
    case 32: {
        edit_text_character *obj = ch->is(32) ? static_cast<edit_text_character *>(ch) : NULL;
        if (obj)
            obj->set_text_value(tu_string(""), false);
        m_unk_CC.push_back(ch);
        break;
    }
    case 2:
        m_unk_AC.push_back(ch);
        break;
    default:
        return;
    }

    ch->m_unk_C.clear();
    hash<as_object *, bool, fixed_size_hash<as_object *> > visited;
    ch->clear_refs(&visited, ch);
    visited.clear();
}

} // namespace gameswf
