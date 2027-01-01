#include "gameswf/as_environment.h"
#include "gameswf/character.h"
#include "gameswf/with_stack_entry.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/bitmap_character.h"
#include "gameswf/generic_character.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/player_context.h"
#include "gameswf/render_handler.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"


namespace gameswf {

enum { CHARACTER_TYPE = 1 };

static FORCE_INLINE character* cast_to_character(as_object* obj)
{
    if (obj == 0)
        return 0;
    character* result = 0;
    if (obj->is(CHARACTER_TYPE))
        result = static_cast<character*>(obj);
    return result;
}

void as_environment::add_frame_barrier()
{
    m_unk_54.push_back(frame_slot());
}

void as_environment::set_target(as_value& target, character* original_target)
{
    if (target.is_string())
    {
        tu_string path = *target.to_tu_string();
        if (path.size() > 0)
        {
            character* tar = cast_to_character(find_target(path.c_str()));
            if (tar != 0)
            {
                set_target(tar);
                return;
            }
        }
        else
        {
            m_unk_50 = original_target;
            return;
        }
    }
    else if (target.is_object())
    {
        character* tar = cast_to_character(find_target(target));
        if (tar != 0)
        {
            set_target(tar);
            return;
        }
    }
}

character* as_environment::get_target() const
{
    return cast_to_character(m_unk_50.get_ptr());
}

void as_environment::set_variable_raw(const tu_string& varname, const as_value& val, const array<with_stack_entry>& with_stack)
{
    for (int i = with_stack.size() - 1; i >= 0; --i)
    {
        as_object* obj = with_stack[i].m_ref_counted.get_ptr();
        as_value unused;
        if (obj != 0 && obj->get_member(reinterpret_cast<const tu_stringi&>(varname), &unused))
        {
            obj->set_member(reinterpret_cast<const tu_stringi&>(varname), val);
            return;
        }
    }

    int local_index = find_local(varname, true);
    if (local_index >= 0)
    {
        m_unk_54[local_index].m_as_value = val;
        return;
    }

    if (m_unk_50 != 0)
        m_unk_50->set_member(reinterpret_cast<const tu_stringi&>(varname), val);
    else
        add_local(varname, val);
}

void as_environment::set_local(const tu_string& varname, const as_value& val)
{
    int index = find_local(varname, false);
    if (index < 0)
        add_local(varname, val);
    else
        m_unk_54[index].m_as_value = val;
}

void as_environment::declare_local(const tu_string& varname)
{
    if (find_local(varname, false) < 0)
        add_local(varname, as_value());
}

void as_environment::add_local(const tu_string& varname, const as_value& val) throw()
{
    m_unk_54.push_back(frame_slot(varname, val));
}

bool as_environment::set_member(const tu_stringi& name, const as_value& val)
{
    if (m_unk_50 != 0)
        return m_unk_50->set_member(name, val);
    return false;
}

bool as_environment::get_member(const tu_stringi& name, as_value* val)
{
    if (m_unk_50 != 0)
        return m_unk_50->get_member(name, val);
    return false;
}

int as_environment::find_local(const tu_string& varname, bool ignore_barrier) const
{
    for (int i = m_unk_54.size() - 1; i >= 0; i--)
    {
        const frame_slot& slot = m_unk_54[i];
        if (slot.m_name.length() == 0 && ignore_barrier == false)
            return -1;
        else if (slot.m_name == varname)
            return i;
    }
    return -1;
}

bool as_environment::parse_path(const tu_string& var_path, tu_string* path, tu_string* var)
{
    const char* colon = strrchr(var_path.c_str(), ':');
    if (colon != 0)
    {
        *var = colon + 1;
        if (colon > var_path.c_str() + 1 && *(colon - 1) == '/')
            --colon;
        *path = var_path;
        path->resize(int(colon - var_path.c_str()));
        return true;
    }

    colon = strrchr(var_path.c_str(), '.');
    if (colon != 0)
    {
        *var = colon + 1;
        *path = var_path;
        path->resize(int(colon - var_path.c_str()));
        return true;
    }
    return false;
}

as_object* as_environment::find_target(const as_value& target) const
{
    if (m_unk_50 != 0)
        return m_unk_50->find_target(target);
    return 0;
}

void as_environment::set_target(character* target) throw()
{
    m_unk_50 = target;
}

as_value as_environment::pop()
{
    as_value result = m_as_value[m_as_value.size() - 1];
    m_as_value.resize(m_as_value.size() - 1);
    return result;
}

}

// gameswf/as_environment_m1.cpp


extern "C" int fn_00410447(const gameswf::tu_stringi &);

namespace gameswf {

static inline void clearValueRef(as_value &val, hash<as_object *, bool, fixed_size_hash<as_object *> > *visited, as_object *this_ptr)
{
    if (val.m_unk_1 == 5 && val.m_tu_string) {
        as_object *obj = reinterpret_cast<as_object *>(val.m_tu_string);
        if (obj == this_ptr) {
            val.drop_refs();
            val.m_unk_1 = 0;
        } else {
            obj->clear_refs(visited, this_ptr);
        }
    }
}

void as_environment::clear_refs(hash<as_object *, bool, fixed_size_hash<as_object *> > *visited, as_object *this_ptr)
{
    if (m_unk_50.get_ptr() == this_ptr)
        m_unk_50 = 0;

    int localCount = m_unk_54.m_unk_4;
    for (int i = 0; i < localCount; ++i)
        clearValueRef(m_unk_54.m_unk_0[i].m_as_value, visited, this_ptr);

    int stackCount = m_as_value.m_unk_4;
    for (int i = 0; i < stackCount; ++i)
        clearValueRef(m_as_value.m_unk_0[i], visited, this_ptr);

    for (int i = 0; i < 4; ++i)
        clearValueRef(m_unk_10[i], visited, this_ptr);

    int localRegCount = m_unk_40.m_unk_4;
    for (int i = 0; i < localRegCount; ++i)
        clearValueRef(m_unk_40.m_unk_0[i], visited, this_ptr);
}

int as_environment::set_variable(const tu_string &varname, const as_value &val, const array<with_stack_entry> &with_stack)
{
    as_object *target = m_unk_50.get_ptr();
    if (target)
        target->is(1);

    tu_string path;
    tu_string var;
    if (parse_path(varname, &path, &var)) {
        const char *pathStr = (path.m_unk_0 != 0xff) ? path.m_unk_1 : path.m_unk_C;
        as_object *found = m_unk_50.get_ptr() ? m_unk_50->find_target(pathStr) : 0;
        if (found && found->is(1)) {
            tu_string varCopy(var);
            found->set_member(*reinterpret_cast<const tu_stringi *>(&varCopy), val);
        }
    } else {
        set_variable_raw(varname, val, with_stack);
    }
    return 0;
}

as_value as_environment::get_variable_raw(const tu_string &varname, const array<with_stack_entry> &with_stack, int *hint) const
{
    as_value val;

    for (int i = with_stack.m_unk_4 - 1; i >= 0; --i) {
        as_object *obj = with_stack.m_unk_0[i].m_ref_counted.get_ptr();
        if (obj && obj->get_member(*reinterpret_cast<const tu_stringi *>(&varname), &val)) {
            if (hint)
                *hint = i;
            return val;
        }
    }

    int localIndex = find_local(varname, true);
    if (localIndex >= 0)
        return m_unk_54.m_unk_0[localIndex].m_as_value;

    if (m_unk_50.get_ptr() && m_unk_50->get_member(*reinterpret_cast<const tu_stringi *>(&varname), &val))
        return val;

    int memberId = fn_00410447(*reinterpret_cast<const tu_stringi *>(&varname));
    switch (memberId) {
    case 0x21: {
        as_object *target = m_unk_50.get_ptr();
        as_object *charTarget = (target && target->is(1)) ? target : 0;
        val.set_as_object(charTarget);
        return val;
    }
    case 0x22:
        val.set_as_object(get_player()->get_global());
        return val;
    case 0x23:
    case 0x24:
        val.set_as_object(reinterpret_cast<as_object *>(get_root()->get_root_movie()));
        return val;
    case 0x3b:
        val.set_as_object(get_player()->get_stage());
        return val;
    default:
        break;
    }

    if (get_player()->get_global()->get_member(*reinterpret_cast<const tu_stringi *>(&varname), &val))
        return val;

    (void)hint;
    return val;
}

as_value as_environment::get_variable(const tu_string &varname, const array<with_stack_entry> &with_stack, int *hint) const
{
    as_object *target = m_unk_50.get_ptr();
    if (target)
        target->is(1);

    tu_string path;
    tu_string var;
    if (parse_path(varname, &path, &var)) {
        const char *pathStr = (path.m_unk_0 != 0xff) ? path.m_unk_1 : path.m_unk_C;
        as_object *found = m_unk_50.get_ptr() ? m_unk_50->find_target(pathStr) : 0;
        if (found) {
            as_value val;
            tu_string varCopy(var);
            found->get_member(*reinterpret_cast<const tu_stringi *>(&varCopy), &val);
            return val;
        }
        found = get_player()->get_global()->find_target(pathStr);
        if (found) {
            as_value val;
            tu_string varCopy(var);
            found->get_member(*reinterpret_cast<const tu_stringi *>(&varCopy), &val);
            return val;
        }
        return as_value();
    }

    return get_variable_raw(varname, with_stack, hint);
}

}

// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Based on public-domain gameswf (r1714): gameswf_environment.cpp


namespace gameswf {

extern glitch::video::ITexture *(*s_texture_loader_callback)(const char *, int &, int &);
extern render_handler *s_render_handler;

character *as_environment::load_file(const char *url, const as_value &target_value)
{
    as_object *found = m_unk_50.get_ptr() ? m_unk_50->find_target(target_value) : NULL;
    character *target = (found && found->is(1)) ? static_cast<character *>(found) : NULL;
    if (target == NULL)
        return NULL;

    // an empty name unloads the movie
    if (url[0] == '\0') {
        character *parent = target->get_parent();
        if (parent)
            parent->remove_display_object(target);
        else
            target->clear_display_objects();
        return NULL;
    }

    tu_string file_name = get_full_url(get_player()->get_workdir(), url);

    switch (get_file_type(file_name.c_str())) {
    case 1: { // SWF
        movie_def_impl *md = get_player()->create_movie(file_name.c_str());
        if (md)
            return target->replace_me(reinterpret_cast<movie_definition *>(md));
        break;
    }
    case 2: // X3DS
        log_error("gameswf is not linked to lib3ds -- can't load 3DS file\n");
        break;
    case 3: // JPG
        log_error("gameswf is not linked to jpeglib -- can't load jpeg image data!\n");
        break;
    default: {
        character *parent = target->get_parent();
        if (!parent) {
            log_error("character can't replace _root\n");
            break;
        }

        glitch::video::ITexture *texture = NULL;
        if (s_texture_loader_callback) {
            int w = 0;
            int h = 0;
            texture = s_texture_loader_callback(file_name.c_str(), w, h);
        }
        if (!texture) {
            texture = static_cast<glitch::video::IVideoDriver *>(get_player()->m_context->m_unk_28)->m_textureManager->getTexture(file_name.c_str(), static_cast<const char *>(NULL)).get();
            if (!texture)
                break;
        }

        bitmap_info *bi = s_render_handler->create_bitmap_info_texture(texture);
        bitmap_character *bitmap = new (static_cast<swf::MemHint>(0)) bitmap_character(get_player(), bi, NULL);
        character *replacement = get_player()->create_generic_character(reinterpret_cast<character_def *>(bitmap), parent, 0);
        replacement->m_smart_ptr_proxy = parent;
        parent->replace_display_object(replacement, *target->m_tu_string, target->m_unk_94, NULL, NULL, NULL, *reinterpret_cast<const float *>(&target->m_unk_90), target->m_unk_96);
        return replacement;
    }
    }
    return NULL;
}

} // namespace gameswf
