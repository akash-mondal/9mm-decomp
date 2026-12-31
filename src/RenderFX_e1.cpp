#include "game/RenderFX.h"
#include "game/render_handler_glitch.h"
#include "gameswf/bitmap_glyph_texture_cache.h"
#include "gameswf/glyph_provider.h"
#include "gameswf/default_bitmap_glyph_provider.h"
#include "gameswf/player_context.h"
#include "gameswf/render_handler.h"
#include "gameswf/sprite_instance.h"
#include "gameswf/texture_cache.h"
#include <string.h>

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {
extern render_handler *s_render_handler;
void register_file_opener_callback(tu_file *(*)(const char *));
void register_fscommand_callback(void (*)(character *, const char *, const char *));
bool get_verbose_parse();
void register_log_callback(void (*)(bool, const char *));
render_handler_glitch *create_render_handler_irrlicht(void *);
void register_texture_loader_callback(glitch::video::ITexture *(*)(const char *, int &, int &));
void standard_method_map_init();
template<typename T> void destruct(const T *);
}

static gameswf::tu_file *fn_00430c14(const char *);
static void fn_0043051e(gameswf::character *, const char *, const char *);
static void fn_00430666(bool, const char *);
static void fn_0043123f(gameswf::character *, const char *, const char *);

gameswf::player_context *RenderFX::s_default_context;

gameswf::character* RenderFX::Find(const char* name, gameswf::character* parent)
{
    if (name && parent) {
        m_depthSearchData.Init(parent, name);
        return DepthSearch(0);
    }
    return 0;
}

void RenderFX::SetOrientation(gameswf::orientation_mode mode)
{
    gameswf::s_render_handler->set_orientation(mode);
}

void RenderFX::ClearGlyphTextureCaches(gameswf::player_context* context)
{
    if (!context) {
        context = s_default_context;
    }
    gameswf::glyph_provider* glyphProvider = context->m_glyph_provider;
    if (glyphProvider && glyphProvider->m_texture_cache) {
        glyphProvider->m_texture_cache->reset();
    }
    gameswf::default_bitmap_glyph_provider* bitmapProvider =
        context->m_default_bitmap_glyph_provider;
    if (bitmapProvider && bitmapProvider->m_bitmap_glyph_texture_cache) {
        bitmapProvider->m_bitmap_glyph_texture_cache->reset();
    }
}

gameswf::character* RenderFX::GetFlashRoot() const
{
    return m_root.m_traits_info->m_root_movie.m_traits_info;
}

void RenderFX::Initialize(RenderFX::InitializationParameters& parameters)
{
    if (s_default_context) {
        return;
    }

    gameswf::register_file_opener_callback(fn_00430c14);
    gameswf::register_fscommand_callback(fn_0043051e);
    if (gameswf::get_verbose_parse()) {
        gameswf::register_log_callback(fn_00430666);
    }
    gameswf::register_fscommand_callback(fn_0043123f);

    render_handler_glitch* handler =
        gameswf::create_render_handler_irrlicht(reinterpret_cast<void*>(parameters.m_unk_0));
    gameswf::s_render_handler = handler;
    handler->open();
    handler->set_antialiased(true);
    if (parameters.m_unk_4) {
        gameswf::register_texture_loader_callback(parameters.m_unk_4);
    }
    gameswf::standard_method_map_init();
    s_default_context = CreateContext(parameters);
}

gameswf::player_context* RenderFX::CreateContext(RenderFX::InitializationParameters& parameters)
{
    gameswf::player_context* context =
        new (swf::MEM_HINT_0) gameswf::player_context();
    gameswf::glyph_provider* glyphProvider = new (swf::MEM_HINT_0) gameswf::glyph_provider(
        parameters.m_unk_C, parameters.m_unk_10, parameters.m_unk_1C, parameters.m_unk_20);
    context->m_glyph_provider = glyphProvider;
    gameswf::default_bitmap_glyph_provider* bitmapProvider =
        new (swf::MEM_HINT_0) gameswf::default_bitmap_glyph_provider(
            parameters.m_unk_14, parameters.m_unk_18, parameters.m_unk_1C);
    context->m_default_bitmap_glyph_provider = bitmapProvider;
    context->m_unk_28 = reinterpret_cast<void *>(parameters.m_unk_0);
    return context;
}

void RenderFX::Unload()
{
    gameswf::render_handler* handler = gameswf::s_render_handler;
    if (handler) {
        handler->reset();
    }

    m_controller.Reset();
    for (int index = 1; index != 4; index++) {
        (&m_controller)[index].Reset();
    }

    m_root.set_ref(0);
    m_unk_38.set_ref(0);
    m_tu_string.resize(0);
    m_tu_string.m_unk_10 |= 0xffffff;
    m_character = 0;
}

gameswf::array<gameswf::character*>* RenderFX::FindCharacters(
    gameswf::character* character, const char* name, int flags)
{
    m_unk_4.resize(0);
    CollectCharacters(character, name, flags);
    return &m_unk_4;
}

void RenderFX::CollectCharacters(gameswf::character* character, const char* name, int flags)
{
    bool visible = (flags & 1) ? (character->m_unk_9B != 0) : true;
    if (character->is(2) && (flags & 2) &&
        !static_cast<gameswf::sprite_instance*>(character)->m_unk_EA) {
        visible = false;
    }
    if (!visible) {
        return;
    }

    if (!name || strstr(character->m_tu_string->c_str(), name)) {
        if (!(flags & 4) || character->m_tu_string->size() != 0) {
            m_unk_4.push_back(character);
        }
    }

    if (character->is(2)) {
        gameswf::sprite_instance* sprite = static_cast<gameswf::sprite_instance*>(character);
        for (int i = 0; i < sprite->m_display_list.m_unk_4; ++i) {
            gameswf::character* child =
                reinterpret_cast<gameswf::character**>(sprite->m_display_list.m_unk_0)[i];
            CollectCharacters(child, name, flags);
        }
    }
}

RenderFX::RenderFX()
    : m_character(0), m_inputBehavior(0), m_unk_FC(0)
{
    for (int index = 0; index < 4; ++index) {
        RenderFX::Controller& controller = (&m_controller)[index];
        controller.m_unk_0 = 0;
        controller.m_unk_4 = 0;
        controller.m_unk_8 = 0;
        controller.m_unk_C = 0;
        controller.m_unk_24 = true;
        controller.Reset();
    }
}

void RenderFX::DestroyContext(gameswf::player_context* context)
{
    if (context) {
        gameswf::destruct(context);
    }
}

gameswf::root* RenderFX::GetRoot() const
{
    return m_root.m_traits_info;
}

void RenderFX::GotoFrame(gameswf::character* character, int frame, bool stop)
{
    if (character && character->is(2)) {
        character->goto_frame(frame);
        character->set_play_state(
            static_cast<gameswf::character::play_state>(!stop));
    }
}

void RenderFX::SetInputBehavior(int behavior)
{
    m_inputBehavior = behavior;
}
