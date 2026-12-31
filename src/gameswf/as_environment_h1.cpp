// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Based on public-domain gameswf (r1714): gameswf_environment.cpp

#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/bitmap_character.h"
#include "gameswf/character.h"
#include "gameswf/generic_character.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/player.h"
#include "gameswf/player_context.h"
#include "gameswf/render_handler.h"
#include "gameswf/tu_string.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

namespace gameswf {

extern glitch::video::ITexture *(*s_texture_loader_callback)(const char *, int &, int &);
extern render_handler *s_render_handler;

void as_environment::load_file(const char *url, const as_value &target_value)
{
    as_object *found = m_unk_50.get_ptr() ? m_unk_50->find_target(target_value) : NULL;
    character *target = (found && found->is(1)) ? static_cast<character *>(found) : NULL;
    if (!target)
        return;

    if (url[0] == '\0') {
        character *parent = target->m_smart_ptr_proxy.get_ptr();
        if (parent) {
            parent->remove_display_object(target);
        } else {
            target->clear_display_objects();
        }
        return;
    }

    player *p = get_player();
    tu_string workdir(p->get_workdir());
    tu_string file_name = get_full_url(workdir, url);
    const char *fn = (file_name.m_unk_0 != 0xff) ? file_name.m_unk_1 : file_name.m_unk_C;

    switch (get_file_type(fn)) {
    case 2: // JPG
        log_error("gameswf is not linked to jpeglib -- can't load jpeg image data!\n");
        return;
    case 3: // X3DS
        log_error("gameswf is not linked to lib3ds -- can't load 3DS file\n");
        return;
    case 1: { // SWF
        movie_def_impl *md = p->create_movie(fn);
        if (md) {
            target->replace_me(reinterpret_cast<movie_definition *>(md));
            return;
        }
        return;
    }
    default:
        break;
    }

    character *parent = target->m_smart_ptr_proxy.get_ptr();
    if (!parent) {
        log_error("character can't replace _root\n");
        return;
    }

    glitch::video::ITexture *texture = NULL;
    if (s_texture_loader_callback) {
        int w = 0, h = 0;
        texture = s_texture_loader_callback(fn, w, h);
    }
    if (!texture) {
        boost::intrusive_ptr<glitch::video::ITexture> loaded =
            static_cast<glitch::video::IVideoDriver *>(p->m_context->m_unk_28)->m_textureManager->getTexture(fn, static_cast<const char *>(NULL));
        if (!loaded)
            return;
        texture = loaded.get();
    }

    bitmap_info *bi = s_render_handler->create_bitmap_info_texture(texture);
    bitmap_character *bitmap = new (static_cast<swf::MemHint>(0)) bitmap_character(p, bi, NULL);
    generic_character *replacement = static_cast<generic_character *>(p->create_generic_character(reinterpret_cast<character_def *>(bitmap), parent, 0));
    replacement->m_smart_ptr_proxy = parent;
    parent->replace_display_object(replacement, *target->m_tu_string, target->m_unk_90, NULL, NULL, NULL, 0.0f, target->m_unk_94);
}

} // namespace gameswf
