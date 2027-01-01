#include "gameswf/player.h"
#include "gameswf/as_object.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/root.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/character_def.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/generic_character.h"
#include "gameswf/hash.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/movie_definition.h"
#include "gameswf/as_property.h"
#include "gameswf/as_value.h"
#include "gameswf/player_context.h"
#include "gameswf/sprite_instance.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/weak_ptr.h"
#include <cstdio>


gameswf::as_object *gameswf::player::get_stage() const
{
    return m_stage.m_traits_info;
}

gameswf::as_object *gameswf::player::get_global() const
{
    return m_global.m_traits_info;
}

void gameswf::player::set_workdir(const char *value)
{
    m_unk_4C.operator=(value);
}

void gameswf::player::set_as_garbage()
{
    m_unk_30 = m_unk_30 + 1;
}

gameswf::root *gameswf::player::get_root()
{
    if (m_unk_44.m_player && !m_unk_44.m_weak_proxy->m_unk_4) {
        m_unk_44.set_ref(0);
        m_unk_44.m_player = 0;
    }
    return reinterpret_cast<gameswf::root *>(m_unk_44.m_player);
}

void gameswf::player::clear_unused_instances()
{
    m_unk_AC.resize(0);
    m_unk_BC.resize(0);
    m_unk_CC.resize(0);
}

// Based on public-domain gameswf (tu-testbed): gameswf_player.cpp


void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

const char *player::get_workdir() const
{
    return m_unk_4C.c_str();
}

void player::set_root(root *m)
{
    reinterpret_cast<weak_ptr<root> &>(m_unk_44) = m;
}

sprite_instance *player::create_sprite_instance(movie_definition_sub *def, root *r, character *parent, int id)
{
    sprite_instance *sprite;
    if (m_unk_AC.size() > 0) {
        sprite = static_cast<sprite_instance *>(m_unk_AC.back().get_ptr());
        sprite->m_root = r;
        reinterpret_cast<smart_ptr<movie_definition_sub> &>(sprite->m_movie_definition) = def;
        sprite->recycle(parent, id);
        if (sprite->m_unk_4 == 1) {
            m_unk_C.push_back(static_cast<as_object *>(sprite));
        }
        sprite->m_unk_34 = m_unk_30;
        m_unk_AC.pop_back();
    } else {
        sprite = new (static_cast<swf::MemHint>(0)) sprite_instance(this, def, r, parent, id);
    }
    return sprite;
}

character *player::create_generic_character(character_def *def, character *parent, int id)
{
    generic_character *ch;
    if (m_unk_BC.size() > 0) {
        ch = static_cast<generic_character *>(m_unk_BC.back().get_ptr());
        reinterpret_cast<smart_ptr<character_def> &>(ch->m_character_def) = def;
        ch->recycle(parent, id);
        if (ch->m_unk_4 == 1) {
            m_unk_C.push_back(static_cast<as_object *>(ch));
        }
        ch->m_unk_34 = m_unk_30;
        m_unk_BC.pop_back();
    } else {
        ch = new (static_cast<swf::MemHint>(0)) generic_character(this, def, parent, id);
    }
    return ch;
}

edit_text_character *player::create_edit_text_character(edit_text_character_def *def, character *parent, int id)
{
    edit_text_character *ch;
    if (m_unk_CC.size() > 0) {
        ch = static_cast<edit_text_character *>(m_unk_CC.back().get_ptr());
        reinterpret_cast<smart_ptr<edit_text_character_def> &>(ch->m_character_def) = def;
        ch->recycle(parent, id);
        if (ch->m_unk_4 == 1) {
            m_unk_C.push_back(static_cast<as_object *>(ch));
        }
        ch->m_unk_34 = m_unk_30;
        m_unk_CC.pop_back();
    } else {
        ch = new (static_cast<swf::MemHint>(0)) edit_text_character(this, parent, def, id);
    }
    return ch;
}

void player::clear_heap()
{
    for (int i = 0; i < m_unk_C.size(); i++) {
        as_object *obj = m_unk_C[i].get_ptr();
        if (obj) {
            if (obj->m_unk_4 > 1) {
                hash<as_object *, bool, fixed_size_hash<as_object *> > visited;
                obj->clear_refs(&visited, obj);
            }
        }
    }
    m_unk_C.resize(0);
}

void player::clear_garbage()
{
    m_global->this_alive();
    for (int i = m_unk_C.size() - 1; i >= 0; i--) {
        as_object *obj = m_unk_C[i].get_ptr();
        if (obj) {
            if (obj->m_unk_34 != m_unk_30) {
                if (obj->m_unk_4 > 1) {
                    hash<as_object *, bool, fixed_size_hash<as_object *> > visited;
                    obj->clear_refs(&visited, obj);
                }
                m_unk_C[i] = m_unk_C.back();
                m_unk_C.remove(m_unk_C.size() - 1);
            }
        }
    }
}

void player::clear_library()
{
    typedef hash<tu_stringi, smart_ptr<character_def>, stringi_hash_functor<tu_stringi> > LibHash;
    for (LibHash::iterator it = m_unk_60.begin(); it != m_unk_60.end(); ++it) {
        if (it->second->m_unk_4 > 1) {
            std::puts("memory leaks is found out: on exit movie_definition_sub ref_count > 1");
            std::printf("this = 0x%p, ref_count = %d\n", it->second.get_ptr(), it->second->m_unk_4);
            while (it->second->m_unk_4 > 1) {
                it->second->drop_ref();
            }
        }
    }
    m_unk_60.clear();
}

smart_ptr<root> player::load_file(const char *infile)
{
    smart_ptr<movie_definition> md = create_movie(infile);
    if (md == 0) {
        std::fprintf(stderr, "error: can't create a movie from '%s'\n", infile);
        return 0;
    }
    smart_ptr<root> m = md->create_instance();
    if (m == 0) {
        std::fwrite("error: can't create movie instance\n", 1, 35, stderr);
        return 0;
    }
    m->get_movie_version();
    return m;
}

player::~player()
{
    clear_unused_instances();
    set_root(0);
    m_global = 0;
    array<player *> &players = m_context->m_unk_14;
    for (int i = 0; i < players.size(); ++i) {
        if (players[i] == this) {
            players.remove(i);
            break;
        }
    }
    clear_heap();
    gameswf_engine_mutex();
    clear_library();
    gameswf_engine_mutex();
}

as_value::as_value(const as_value &getter, const as_value &setter)
    : m_unk_0(0), m_unk_1(6), m_property_target(0)
{
    m_as_property = new (static_cast<swf::MemHint>(0)) as_property(getter, setter);
    m_as_property->add_ref();
}

} // namespace gameswf

// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Based on public-domain gameswf (r1714): gameswf_player.cpp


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
}

} // namespace gameswf
