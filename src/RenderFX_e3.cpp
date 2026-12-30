#include "game/RenderFX.h"
#include "gameswf/as_environment.h"
#include "gameswf/bitmap_glyph_provider.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/glyph_provider.h"
#include "gameswf/player_context.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/weak_proxy.h"
#include <string.h>

void* operator new(unsigned long, swf::MemHint);

namespace gameswf {

tu_string call_method(
    as_environment* environment,
    as_object* object,
    const char* method,
    const as_value* args,
    int argCount);

}

void RenderFX::SetText(const char* name, const char* text, bool update)
{
    SetText(Find(name), text, update);
}

void RenderFX::SetText(const char* name, const char* text, bool update, float size)
{
    gameswf::edit_text_character* character = Find(name);
    character->Resize(size);
    SetText(static_cast<gameswf::character*>(character), text, update);
}

RenderFX::~RenderFX()
{
    Unload();
    gameswf::free_internal(
        const_cast<char*>(m_tu_string.m_unk_C),
        static_cast<unsigned long>(m_tu_string.m_unk_10));
    reinterpret_cast<unsigned char*>(&m_tu_string)[0] = 1;
}

void RenderFX::ClearFonts(gameswf::player_context* context)
{
    if (!context) {
        context = s_default_context;
    }

    gameswf::tu_string empty;

    for (int index = 0; index < context->m_unk_14.m_unk_4; ++index) {
        RenderFX* renderFX = context->m_unk_14.m_unk_0[index]->m_renderFX;
        gameswf::array<gameswf::character*>* characters =
            renderFX->FindCharacters(
                renderFX->m_root.m_traits_info->m_root_movie.m_traits_info,
                0,
                0);

        for (int characterIndex = 0;
             characterIndex < characters->m_unk_4;
             ++characterIndex) {
            gameswf::character* character =
                characters->m_unk_0[characterIndex];
            if (character->is(0x20)) {
                static_cast<gameswf::edit_text_character*>(
                    characters->m_unk_0[characterIndex])
                    ->set_text_value(empty, false);
            }
        }
    }

    if (context->m_glyph_provider) {
        context->m_glyph_provider->clear();
    }
    if (context->m_default_bitmap_glyph_provider) {
        reinterpret_cast<gameswf::bitmap_glyph_provider*>(
            context->m_default_bitmap_glyph_provider)->clear();
    }
}

void RenderFX::SetTextWithCorrection(
    const char* name, const char* text, bool update, float correction, float scale)
{
    gameswf::edit_text_character* character = Find(name);
    if (!character || !character->is(0x20)) {
        return;
    }

    if (correction < 0.0f) {
        character->m_unk_1B0 = correction;
    }
    if (static_cast<double>(scale) < 1.0) {
        character->Resize(scale);
    }

    gameswf::tu_string value(text);
    character->set_text_value(value, update);
}

int RenderFX::Load(const char* path, gameswf::player_context* context)
{
    if (!context) {
        context = s_default_context;
    }

    m_tu_string = path;
    m_unk_38.set_ref(new gameswf::player(context));
    m_unk_38.m_traits_info->m_renderFX = this;

    const char* end = path + strlen(path);
    while (end >= path && *end != '/' && *end != '\\') {
        --end;
    }

    int workdirLength = static_cast<int>(end - path) + 1;
    if (workdirLength > 0) {
        gameswf::tu_string workdir(path, workdirLength);
        m_unk_38.m_traits_info->set_workdir(workdir.c_str());
    }

    m_root.set_ref(m_unk_38.m_traits_info->load_file(path).m_traits_info);
    m_character = m_root.m_traits_info->m_root_movie.m_traits_info;
    return 0;
}

int RenderFX::InvokeASCallback(
    gameswf::character* character,
    const char* method,
    const gameswf::as_value* args,
    int argCount)
{
    if (!character) {
        return 0;
    }

    gameswf::character* target = character;
    if (!character->is(2)) {
        gameswf::weak_ptr<gameswf::character>& proxy =
            character->m_smart_ptr_proxy;
        if (!proxy.m_player) {
            return 0;
        }
        if (!proxy.m_unk_0.m_traits_info->m_unk_4) {
            reinterpret_cast<gameswf::smart_ptr_proxy*>(&proxy)->set_ref(0);
            proxy.m_player = 0;
            return 0;
        }
        if (!proxy.m_player->is(2)) {
            return 0;
        }
        if (!proxy.m_player) {
            return 0;
        }
        if (!proxy.m_unk_0.m_traits_info->m_unk_4) {
            reinterpret_cast<gameswf::smart_ptr_proxy*>(&proxy)->set_ref(0);
            proxy.m_player = 0;
            return 0;
        }
        target = proxy.m_player;
    }

    character->add_ref();
    gameswf::call_method(target->get_environment(), character, method, args, argCount);
    character->drop_ref();
    return 1;
}

void RenderFX::ResetFocus(int controllerIndex)
{
    SetFocus(0, controllerIndex);
    (&m_controller)[controllerIndex].m_unk_20.set_ref(0);
}
