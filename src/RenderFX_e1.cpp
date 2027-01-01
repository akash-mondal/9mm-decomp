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
#include "gameswf/tu_file.h"
#include "game/MenuFX.h"
#include "game/MenuState.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/weak_proxy.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"
#include "gameswf/matrix.h"
#include "gameswf/player.h"
#include "gameswf/point.h"
#include "gameswf/tu_string.h"
#include <cstdio>
#include <cstring>
#include "gameswf/array.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/cxform.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/rect.h"
#include "gameswf/rgba.h"
#include "gameswf/root.h"
#include <float.h>
#include "gameswf/tu_stringi.h"
#include "gameswf/as_environment.h"
#include "gameswf/bitmap_glyph_provider.h"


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

static gameswf::tu_file *file_opener(const char *);
static void fs_callback(gameswf::character *, const char *, const char *);
static void log_callback(bool, const char *);
static void fscommand_callback_handler(gameswf::character *, const char *, const char *);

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
    if (context->m_glyph_provider && context->m_glyph_provider->m_texture_cache) {
        read_again(context->m_glyph_provider->m_texture_cache)->reset();
    }
    if (context->m_default_bitmap_glyph_provider && context->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache) {
        read_again(context->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache)->reset();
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

    gameswf::register_file_opener_callback(file_opener);
    gameswf::register_fscommand_callback(fs_callback);
    if (gameswf::get_verbose_parse()) {
        gameswf::register_log_callback(log_callback);
    }
    gameswf::register_fscommand_callback(fscommand_callback_handler);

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

    for (int index = 0; index != 4; index++) {
        m_controller[index].Reset();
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
    if (character->is(2)) {
        gameswf::sprite_instance* sprite = static_cast<gameswf::sprite_instance*>(character);
        if ((flags & 2) && !sprite->m_unk_EA) {
            visible = false;
        }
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

static void message_log(char const *msg) __attribute__((used, regparm(1)));
static void message_log(char const *msg)
{
    if (gameswf::get_verbose_parse())
    {
        fputs(msg, stdout);
        fflush(stdout);
    }
}

static void message_log(const char *);

static void log_callback(bool error, const char *message)
{
    if (error)
    {
        message_log(message);
        fputs(message, stderr);
        fflush(stderr);
    }
    else
    {
        message_log(message);
    }
}


static gameswf::tu_file *file_opener(char const *filename)
{
    gameswf::tu_file *f = new (swf::MEM_HINT_0) gameswf::tu_file(filename, "rb");
    return f;
}


void MenuFX::OnEvent(RenderFX::Event &event)
{
    if (m_unk_114.m_unk_4 <= 0)
        return;

    GetStateHandler(event.m_character)->OnEvent(event);
}

bool MenuFX::CanHandleEvent(RenderFX::Event &event)
{
    if (m_unk_114.m_unk_4 <= 0)
        return true;

    MenuFX::State *state = GetStateHandler(event.m_character);
    return state->CanHandleEvent(event);
}

MenuFX::State *MenuFX::GetStateHandler(gameswf::character *character)
{
    for (int index = m_unk_114.m_unk_4 - 1; index >= 0; --index) {
        for (gameswf::character *current = character; current;) {
            MenuFX::State *state = m_unk_114.m_unk_0[index];
            if (state->m_unk_48.m_player != NULL) {
                if (!state->m_unk_48.m_unk_0->m_unk_4) {
                    reinterpret_cast<gameswf::smart_ptr_proxy *>(&state->m_unk_48)
                        ->set_ref(0);
                    state->m_unk_48.m_player = 0;
                } else {
                    if (state->m_unk_48.m_player == current)
                        return state;
                }
            }

            if (current->m_smart_ptr_proxy.m_player &&
                !current->m_smart_ptr_proxy.m_unk_0->m_unk_4) {
                reinterpret_cast<gameswf::smart_ptr_proxy *>(
                    &current->m_smart_ptr_proxy)->set_ref(0);
                current->m_smart_ptr_proxy.m_player = 0;
            }
            current = current->m_smart_ptr_proxy.m_player;
        }
    }

    return GetCurrentState();
}

void MenuFX::PushMenu(const char *name)
{
    SetMenu(name, true);
}

void MenuFX::SwitchMenu(const char *name)
{
    SetMenu(name, false);
}

void MenuFX::PopAll()
{
    while (read_again(m_unk_114.m_unk_4) > 0) {
        int last = m_unk_114.m_unk_4 - 1;
        m_unk_114.m_unk_0[last]->Hide();
        last = m_unk_114.m_unk_4 - 1;
        m_unk_114.m_unk_0[last]->m_unk_58 = 2;
        m_unk_114.resize(m_unk_114.m_unk_4 - 1);
    }
    m_character = m_root.m_traits_info->m_root_movie.m_traits_info;
}

void MenuFX::RegisterState(MenuFX::State *state, const char *name)
{
    state->m_menuFX = this;
    m_unk_104.append(&state, 1);
    if (name == NULL)
        name = state->pad_8;

    gameswf::edit_text_character *character = Find(name);
    state->m_unk_48 = character;
    character->m_unk_9B = false;
    state->Create();
}

void MenuFX::Unload()
{
    RenderFX::Unload();
    RenderFX::Controller *controllers = m_controller;
    for (int index = 0; index < 4; ++index)
        controllers[index].Reset();
    m_unk_104.resize(0);
    m_unk_114.resize(0);
}

void MenuFX::OnFSCommand(const char *command, const char *args)
{
    if (m_unk_114.m_unk_4 > 0)
        GetCurrentState()->OnFSCommand(command, args);
}

MenuFX::MenuFX()
{
    m_unk_FC = static_cast<RenderFX::EventListener *>(this);
}

MenuState *MenuFX::GetState(const char *name)
{
    for (int index = 0; index < m_unk_104.m_unk_4; index++) {
        MenuState *state = static_cast<MenuState *>(m_unk_104.m_unk_0[index]);
        if (!strcmp(state->pad_8, name))
            return state;
    }
    return NULL;
}

MenuFX::State *MenuFX::GetCurrentState()
{
    if (m_unk_114.m_unk_4 > 0)
        return m_unk_114.m_unk_0[m_unk_114.m_unk_4 - 1];
    return NULL;
}

MenuFX::~MenuFX()
{
}


void *operator new(unsigned long, swf::MemHint);

namespace gameswf {
bool get_verbose_parse();
}

bool CanHandleMouseEvent(gameswf::character *character)
{
    if (!character)
        return false;

    if (strstr(character->m_tu_string->c_str(), "btn")) {
        if (character->is(2))
            return *reinterpret_cast<const bool *>(reinterpret_cast<const char *>(character) + 0xea);
        return true;
    }

    return character->m_unk_9C;
}

gameswf::point GetLocalPosition(gameswf::character *character, float x, float y)
{
    y *= 20.0f;
    x *= 20.0f;

    gameswf::matrix world = *character->get_world_matrix();
    gameswf::matrix inv;
    inv.set_inverse(world);

    gameswf::point result;
    result.m_unk_0 = x * inv.m_unk_0 + y * inv.m_unk_4 + inv.m_unk_8;
    result.m_unk_4 = x * inv.m_unk_C + y * inv.m_unk_10 + inv.m_unk_14;
    return result;
}


bool sprite_can_handle_mouse_event_callback(gameswf::character *a_character)
{
    return CanHandleMouseEvent(a_character);
}


namespace gameswf {
extern render_handler* s_render_handler;
}

static inline const char* TuStringCStr(const gameswf::tu_string* s)
{
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(s);
    if (raw[0] == 0xFF) {
        return s->m_unk_C;
    }
    return reinterpret_cast<const char*>(raw + 1);
}

static inline int TuStringLength(const gameswf::tu_string* s)
{
    const signed char* raw = reinterpret_cast<const signed char*>(s);
    if (raw[0] == -1) {
        return *reinterpret_cast<const int*>(raw + 4);
    }
    return raw[0];
}

static inline float ClampFinite(float value)
{
    if (!(value >= -FLT_MAX && value <= FLT_MAX)) {
        return 0.0f;
    }
    return value;
}

gameswf::character* RenderFX::DepthSearch(int level)
{
    gameswf::array<int>& levelOffsets = *reinterpret_cast<gameswf::array<int>*>(&m_depthSearchData.m_unk_0);
    int start = levelOffsets[level];
    int end = level + 1 < levelOffsets.m_unk_4 ? levelOffsets[level + 1] : m_depthSearchData.m_unk_10.m_unk_4;
    int count = m_depthSearchData.m_unk_10.m_unk_4;
    levelOffsets.push_back(count);

    const char* lastPath = 0;
    const char* lastDot = 0;
    for (int i = start; i < end; ++i) {
        RenderFX::DepthSearchEntry* entries = reinterpret_cast<RenderFX::DepthSearchEntry*>(
            m_depthSearchData.m_unk_10.m_unk_0);
        RenderFX::DepthSearchEntry& entry = entries[i];
        const char* path = entry.m_unk_4;
        if (!path)
            return 0;
        const char* dot = lastDot;
        if (path != lastPath) {
            dot = strchr(path, '.');
            if (!dot)
                dot = path + strlen(path);
            lastDot = dot;
            lastPath = path;
        }

        gameswf::character* ch = entry.m_unk_0;
        int nameLen = ch->m_tu_string->size();
        int partLen = dot - path;
        const char* nextPath = path;
        if (partLen == nameLen && strncmp(ch->m_tu_string->c_str(), path, partLen) == 0) {
            if (*dot == '\0')
                return ch;
            nextPath = dot + 1;
        }

        if (ch->is(2)) {
            gameswf::sprite_instance* sprite = static_cast<gameswf::sprite_instance*>(ch);
            for (int c = 0; c < sprite->m_display_list.m_unk_4; ++c) {
                gameswf::character** children = reinterpret_cast<gameswf::character**>(sprite->m_display_list.m_unk_0);
                RenderFX::DepthSearchEntry childEntry;
                childEntry.m_unk_0 = children[c];
                childEntry.m_unk_4 = nextPath;
                m_depthSearchData.m_unk_10.push_back(childEntry);
            }
        }
    }

    if (levelOffsets[levelOffsets.m_unk_4 - 1] == m_depthSearchData.m_unk_10.m_unk_4)
        return 0;
    return DepthSearch(level + 1);
}

void RenderFX::SetColorTransform(gameswf::character* ch, unsigned int mul, unsigned int add)
{
    if (!ch) {
        return;
    }

    gameswf::cxform colorTransform;
    colorTransform.m_unk_0 = ClampFinite(static_cast<float>((mul >> 16) & 0xFF) / 255.0f);
    colorTransform.m_unk_8 = ClampFinite(static_cast<float>((mul >> 8) & 0xFF) / 255.0f);
    colorTransform.m_unk_10 = ClampFinite(static_cast<float>(mul & 0xFF) / 255.0f);
    colorTransform.m_unk_18 = ClampFinite(static_cast<float>((mul >> 24) & 0xFF) / 255.0f);
    colorTransform.m_unk_4 = ClampFinite(static_cast<float>((add >> 16) & 0xFF));
    colorTransform.m_unk_C = ClampFinite(static_cast<float>((add >> 8) & 0xFF));
    colorTransform.m_unk_14 = ClampFinite(static_cast<float>(add & 0xFF));
    colorTransform.m_unk_1C = ClampFinite(static_cast<float>((add >> 24) & 0xFF));
    ch->set_cxform(colorTransform);
}

void RenderFX::SetPosition(gameswf::character* ch, int x, int y)
{
    if (!ch) {
        return;
    }

    gameswf::matrix* cur = ch->m_matrix;
    gameswf::matrix m;

    float fy = static_cast<float>(y) * 20.0f;
    float fx = static_cast<float>(x) * 20.0f;
    m.m_unk_8 = ClampFinite(fy * m.m_unk_4 + fx + m.m_unk_8);
    m.m_unk_14 = ClampFinite(fx * m.m_unk_C + fy + m.m_unk_14);

    float rot = ch->m_matrix->get_rotation();
    float a = ch->m_matrix->m_unk_0;
    float b = ch->m_matrix->m_unk_4;
    float c = ch->m_matrix->m_unk_C;
    float d = ch->m_matrix->m_unk_10;
    float sy = __builtin_sqrtf(d * d + c * c);
    float sx = __builtin_sqrtf(a * a + b * b);
    if (a * d - b * c < 0.0f) {
        sx = -sx;
    }
    m.set_scale_rotation(sx, sy, rot);
    ch->set_matrix(m);
}

namespace gameswf {
extern render_handler* s_render_handler;
}
void RenderFX::ForceTexturesToVRAM(bool force, gameswf::player_context* ctx)
{
    gameswf::rect coordinates;
    coordinates.m_unk_0 = 0.0f;
    coordinates.m_unk_8 = 0.0f;
    coordinates.m_unk_4 = 0.0f;
    coordinates.m_unk_C = 0.0f;
    gameswf::rect screen;
    screen.m_unk_0 = 0.0f;
    screen.m_unk_8 = 0.0f;
    screen.m_unk_4 = 1.0f;
    screen.m_unk_C = 1.0f;
    gameswf::matrix identityMatrix;
    gameswf::rgba white(255, 255, 255, 255);

    if (!ctx) {
        ctx = s_default_context;
    }

    if (ctx->m_glyph_provider->m_texture_cache) {
        ctx->m_glyph_provider->m_texture_cache->m_unk_34.m_traits_info->layout();
    }

    if (ctx->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache) {
        ctx->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache->m_unk_34.m_traits_info->layout();
    }

    for (int i = 0; i < ctx->m_unk_14.m_unk_4; ++i) {
        gameswf::player* pl = ctx->m_unk_14.m_unk_0[i];
        if (force) {
            pl->get_root()->begin_display();
        }
        gameswf::movie_def_impl* movieDef = pl->get_root()->m_unk_C.m_traits_info;
        for (int j = 0; j < movieDef->m_unk_9C.m_unk_4; ++j) {
            reinterpret_cast<gameswf::bitmap_info**>(movieDef->m_unk_9C.m_unk_0)[j]->layout();
            if (force) {
                gameswf::s_render_handler->draw_bitmap(identityMatrix, reinterpret_cast<gameswf::bitmap_info**>(movieDef->m_unk_9C.m_unk_0)[j], coordinates, screen, white);
            }
        }
        if (force) {
            pl->get_root()->end_display();
        }
    }
}

void RenderFX::SendEvent(RenderFX::Event& ev)
{
    m_unk_FC->OnEvent(ev);
    if (!ev.m_unk_24) {
        switch (ev.m_unk_8) {
        case 0: InvokeASCallback(ev.m_character, "on_focus_in", 0, 0); break;
        case 1: InvokeASCallback(ev.m_character, "on_focus_out", 0, 0); break;
        case 2: InvokeASCallback(ev.m_character, "on_clicked", 0, 0); break;
        case 4: InvokeASCallback(ev.m_character, "onPress", 0, 0); break;
        case 6: InvokeASCallback(ev.m_character, "onRelease", 0, 0); break;
        case 7: InvokeASCallback(ev.m_character, "onReleaseOutside", 0, 0); break;
        case 8: InvokeASCallback(ev.m_character, "onRollOver", 0, 0); break;
        case 9: InvokeASCallback(ev.m_character, "onRollOut", 0, 0); break;
        case 10: InvokeASCallback(ev.m_character, "onDragOver", 0, 0); break;
        case 11: InvokeASCallback(ev.m_character, "onDragOut", 0, 0); break;
        default: break;
        }
    }
}

static inline void InitEvent(RenderFX::Event &event, gameswf::character *character, unsigned int type, int controller)
{
    event.m_unk_C = event.m_unk_10 = 0.0f;
    event.m_unk_14 = 0.0f;
    event.m_unk_18 = 0;
    event.m_unk_8 = type;
    event.m_character = character;
    event.m_name = character->m_tu_string->c_str();
    event.m_unk_25[0] = 0;
    event.m_unk_1C = 0;
    event.m_unk_24 = false;
    event.m_unk_20 = controller;
}

template<typename T, typename U> inline __typeof__(T() & U()) hBitsOf(T a, U b) { return a & b; }

void RenderFX::SetFocus(gameswf::character* ch, int controllerIndex)
{
    RenderFX::Controller* controllers = m_controller;
    gameswf::character* prev = controllers[controllerIndex].m_unk_10.m_traits_info;
    if (prev == ch) {
        return;
    }

    if ((m_inputBehavior & 0x40) == 0 && prev && prev->is(2)) {
        if (static_cast<gameswf::sprite_instance*>(prev)->m_unk_EA) {
            GotoFrame(prev, "focus_out", true);
            RenderFX::Event ev;
            ev.m_unk_10 = 0;
            ev.m_unk_C = 0;
            ev.m_unk_14 = 0;
            ev.m_unk_18 = 0;
            ev.m_unk_8 = 1;
            ev.m_character = prev;
            ev.m_name = prev->m_tu_string->c_str();
            ev.m_unk_25[0] = 0;
            ev.m_unk_1C = 0;
            ev.m_unk_24 = false;
            ev.m_unk_20 = controllerIndex;
            SendEvent(ev);
        }
    }

    controllers[controllerIndex].m_unk_10.set_ref(ch);

    if ((hBitsOf(m_inputBehavior, 0x40)) == 0 && ch) {
        RenderFX::Event ev;
        ev.m_unk_10 = 0;
        ev.m_unk_C = 0;
        ev.m_unk_14 = 0;
        ev.m_unk_18 = 0;
        ev.m_unk_8 = 0;
        ev.m_character = ch;
        ev.m_name = ch->m_tu_string->c_str();
        ev.m_unk_25[0] = 0;
        ev.m_unk_1C = 0;
        ev.m_unk_24 = false;
        ev.m_unk_20 = controllerIndex;
        if (m_unk_FC->CanHandleEvent(ev)) {
            GotoFrame(ch, "focus_in", true);
            SendEvent(ev);
        } else {
            controllers[controllerIndex].m_unk_10.set_ref(0);
        }
    }
}


gameswf::edit_text_character* RenderFX::Find(const char* name)
{
    gameswf::character* character = Find(name, m_character);
    if (!character) {
        character = Find(name, m_root.m_traits_info->m_root_movie.m_traits_info);
    }

    if (!character) {
        gameswf::character* target = static_cast<gameswf::character*>(
            m_root.m_traits_info->get_root_movie()->find_target(name));
        if (target && target->is(1))
            character = target;
    }

    return static_cast<gameswf::edit_text_character*>(character);
}

void RenderFX::GotoFrame(const char* name, int frame, bool stop)
{
    gameswf::edit_text_character* character = Find(name);
    if (character) {
        GotoFrame(character, frame, stop);
    }
}

void RenderFX::SetVisible(const char* name, bool visible)
{
    gameswf::edit_text_character* character = Find(name);
    if (character) {
        character->m_unk_9B = visible;
    }
}

void RenderFX::SetViewport(int x, int y, int width, int height)
{
    gameswf::root* root = m_unk_38.m_traits_info->get_root();
    if (root) {
        root->add_ref();
        root->set_display_viewport(x, y, width, height);
        root->drop_ref();
    } else {
        root->set_display_viewport(x, y, width, height);
    }
}

void RenderFX::Render()
{
    gameswf::root* root = m_unk_38.m_traits_info->get_root();
    if (root) {
        root->add_ref();
        root->display();
        root->drop_ref();
    } else {
        root->display();
    }
}

void RenderFX::SetAlpha(const char* name, float alpha)
{
    gameswf::edit_text_character* character = Find(name);
    if (!character) {
        return;
    }

    gameswf::cxform transform = gameswf::cxform::identity;
    if (!(alpha >= -FLT_MAX && alpha <= FLT_MAX)) {
        alpha = 0.0f;
    }
    transform.m_unk_18 = alpha;
    character->set_cxform(transform);
}

void RenderFX::SetPosition(const char* name, int x, int y)
{
    SetPosition(Find(name), x, y);
}

bool RenderFX::GotoFrame(gameswf::character* character, const char* frameName, bool stop)
{
    if (character && character->is(2)) {
        if (character->goto_labeled_frame(gameswf::tu_stringi(frameName))) {
            character->set_play_state(static_cast<gameswf::character::play_state>(!stop));
            return true;
        }
    }
    return false;
}

void RenderFX::GotoFrame(const char* name, const char* frameName, bool stop)
{
    GotoFrame(Find(name), frameName, stop);
}

bool RenderFX::PlayAnim(gameswf::character* character, const char* animation, int animationIndex)
{
    return GotoFrame(character, animation, true);
}

void RenderFX::SetEnabled(gameswf::character* character, bool enabled)
{
    if (character && character->is(2)) {
        gameswf::sprite_instance* sprite = static_cast<gameswf::sprite_instance*>(character);
        if (sprite->m_unk_EA != enabled) {
            if (!(m_inputBehavior & 0x40)) {
                if (enabled) {
                    if (!GotoFrame(character, "activated", true)) {
                        GotoFrame(character, "focus_out", true);
                    }
                } else {
                    GotoFrame(character, "disabled", true);
                }
            }
        }
        sprite->m_unk_EA = enabled;
    }
}

void RenderFX::SetText(gameswf::character* character, const char* text, bool update)
{
    if (character && character->is(0x20)) {
        gameswf::tu_string value(text);
        static_cast<gameswf::edit_text_character*>(character)->set_text_value(value, update);
    }
}

unsigned int RenderFX::GetTextHeight(const char *text)
{
    gameswf::edit_text_character *a_edit_text_character = Find(text);
    if (a_edit_text_character) {
        return static_cast<int>((a_edit_text_character->m_rect.m_unk_C - a_edit_text_character->m_rect.m_unk_8) / 2e+01f);
    }
    return 0;
}

unsigned int RenderFX::GetTextWidth(const char *text)
{
    gameswf::edit_text_character *a_edit_text_character = Find(text);
    if (a_edit_text_character) {
        return static_cast<int>((a_edit_text_character->m_rect.m_unk_4 - a_edit_text_character->m_rect.m_unk_0) / 2e+01f);
    }
    return 0;
}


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
}

void RenderFX::ClearFonts(gameswf::player_context* context)
{
    if (!context) {
        context = s_default_context;
    }
    gameswf::tu_string empty;
    for (int i = 0; i < context->m_unk_14.m_unk_4; ++i) {
        RenderFX* owner = context->m_unk_14.m_unk_0[i]->m_renderFX;
        gameswf::array<gameswf::character*>* found =
            owner->FindCharacters(owner->m_root.m_traits_info->m_root_movie.m_traits_info, 0, 0);
        for (int j = 0; j < found->m_unk_4; ++j) {
            if (found->m_unk_0[j]->is(0x20)) {
                static_cast<gameswf::edit_text_character*>(found->m_unk_0[j])->set_text_value(empty, false);
            }
        }
    }

    if (context->m_glyph_provider) {
        context->m_glyph_provider->clear();
    }
    if (context->m_default_bitmap_glyph_provider) {
        context->m_default_bitmap_glyph_provider->clear();
    }
}

void RenderFX::SetTextWithCorrection(
    const char* name, const char* text, bool update, float correction, float scale)
{
    gameswf::edit_text_character* character = Find(name);
    if (character && character->is(0x20)) {
        if (correction < 0.0f) {
            character->m_unk_1B0 = correction;
        }
        double s = scale;
        if (s < 0.99) {
            character->Resize(scale);
        }

        gameswf::tu_string value(text);
        character->set_text_value(value, update);
    }
}

void RenderFX::Load(const char* path, gameswf::player_context* context)
{
    context = context ? context : s_default_context;

    m_tu_string = path;
    m_unk_38.set_ref(new (swf::MEM_HINT_0) gameswf::player(context));
    m_unk_38.m_traits_info->m_renderFX = this;

    {
    gameswf::tu_string workdirTemp;
    const char* end = path + strlen(path);
    while (end >= path && *end != '/' && *end != '\\') {
        --end;
    }

    const int workdirLength = static_cast<int>(end - path) + 1;
    if (workdirLength > 0) {
        gameswf::tu_string workdir(path, workdirLength);
        m_unk_38.m_traits_info->set_workdir(workdir.c_str());
    }

    }
    m_root.set_ref(m_unk_38.m_traits_info->load_file(path).m_traits_info);
    m_character = m_root.m_traits_info->m_root_movie.m_traits_info;
}

int RenderFX::InvokeASCallback(gameswf::character *character, const char *method, const gameswf::as_value *args, int argCount)
{
    if (!character)
        return 0;

    gameswf::character *target = character;
    if (!character->is(2)) {
        const gameswf::weak_ptr<gameswf::character> &parent = character->m_smart_ptr_proxy;
        if (parent.get_ptr() == NULL || !parent.get_ptr()->is(2))
            return 0;
        target = parent.get_ptr();
    }

    character->add_ref();
    gameswf::call_method(target->get_environment(), character, method, args, argCount);
    character->drop_ref();
    return 1;
}

void RenderFX::ResetFocus(int controllerIndex)
{
    SetFocus(0, controllerIndex);
    m_controller[controllerIndex].m_unk_20.set_ref(0);
}


static inline MenuFX::State *StateAt(const gameswf::array<MenuFX::State *> &states, int index)
{
    return states.m_unk_0[index];
}

static inline MenuFX::State *FindState(const gameswf::array<MenuFX::State *> &states, const char *name)
{
    for (int i = 0; i < states.m_unk_4; ++i) {
        MenuFX::State *state = StateAt(states, i);
        if (strcmp(state->pad_8, name) == 0)
            return state;
    }
    return 0;
}

static inline void CheckProxy(gameswf::weak_ptr<gameswf::character> *ptr)
{
    if (ptr->m_player) {
        if (!ptr->m_unk_0->m_unk_4) {
            reinterpret_cast<gameswf::smart_ptr_proxy *>(ptr)->set_ref(0);
            ptr->m_player = 0;
        }
    }
}

static inline gameswf::character *GetCharacter(gameswf::weak_ptr<gameswf::character> &ptr)
{
    CheckProxy(&ptr);
    return ptr.m_player;
}

static inline bool HasControllerCharacter(RenderFX *fx)
{
    for (int i = 0; i < 4; ++i) {
        if (fx->m_controller[i].m_unk_1C.m_traits_info)
            return true;
    }
    return false;
}

void MenuFX::PopMenu()
{
    State *state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->LostFocus();

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->Hide();

    if (!(m_inputBehavior & 0x40)) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        GotoFrame(GetCharacter(state->m_unk_48), "hide", true);
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->m_unk_58 = 2;

    if (m_inputBehavior & 8) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (GetCharacter(state->m_unk_48)->is(2)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            static_cast<gameswf::sprite_instance *>(GetCharacter(state->m_unk_48))->m_unk_EA = false;
        }
    }

    m_character = m_root.m_traits_info->m_root_movie.m_traits_info;
    m_unk_114.resize(m_unk_114.m_unk_4 - 1);

    if (m_unk_114.m_unk_4 <= 0)
        return;

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    GetCharacter(state->m_unk_48)->m_unk_9B = true;

    if (m_inputBehavior & 8) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (GetCharacter(state->m_unk_48)->is(2)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            static_cast<gameswf::sprite_instance *>(GetCharacter(state->m_unk_48))->m_unk_EA = true;
        }
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    m_character = GetCharacter(state->m_unk_48);

    if (!(m_inputBehavior & 0x40)) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (!GotoFrame(GetCharacter(state->m_unk_48), "focus_in", true)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            GotoFrame(GetCharacter(state->m_unk_48), "show", true);
        }
    }

    if (m_inputBehavior & 1) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (GetCharacter(state->m_unk_50)) {
            ResetFocus(0);
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            SetFocus(GetCharacter(state->m_unk_50), 0);
        }
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->GotFocus();

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->m_unk_58 = 3;
}

void MenuFX::Update(int deltaTime, bool paused)
{
    RenderFX::Update(deltaTime, paused);

    if (m_unk_114.m_unk_4 >= 1) {
        State *top = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        top->Update(deltaTime);
    }

    for (int i = m_unk_114.m_unk_4 - 2; i >= 0; --i) {
        State *state = StateAt(m_unk_114, i);
        if (GetCharacter(state->m_unk_48)->m_unk_9B) {
            state = StateAt(m_unk_114, i);
            state->UpdateBackground(deltaTime);
        }
    }

    for (int i = 0; i < m_unk_104.m_unk_4; ++i) {
        State *state = StateAt(m_unk_104, i);
        if (state->m_unk_58 != 2)
            continue;

        if (GetCharacter(state->m_unk_48)->get_play_state() != 1)
            continue;

        state = StateAt(m_unk_104, i);
        if (!GetCharacter(state->m_unk_48)->m_unk_9B)
            continue;

        if (!HasControllerCharacter(this)) {
            state = StateAt(m_unk_104, i);
            GetCharacter(state->m_unk_48)->m_unk_9B = false;
        }
    }
}

void MenuFX::SetMenu(const char *name, bool push)
{
    State *state = FindState(m_unk_104, name);
    if (!state)
        return;

    if (m_unk_114.m_unk_4 > 0) {
        State *previous = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        previous->LostFocus();
        if (!push)
            previous->Hide();

        if (!(m_inputBehavior & 0x40)) {
            if (push && GotoFrame(GetCharacter(previous->m_unk_48), "focus_out", true))
                previous->m_unk_58 = 4;
            else if (GotoFrame(GetCharacter(previous->m_unk_48), "hide", true))
                previous->m_unk_58 = 2;
        }

        previous->m_unk_50 = m_controller[0].m_unk_10.m_traits_info;

        if (m_inputBehavior & 8) {
            if (GetCharacter(state->m_unk_48)->is(2)) {
                static_cast<gameswf::sprite_instance *>(GetCharacter(previous->m_unk_48))->m_unk_EA = false;
            }
        }
    }

    if (!push)
        m_unk_114.resize(m_unk_114.m_unk_4 - 1);
    m_unk_114.append(&state, 1);

    GetCharacter(state->m_unk_48)->m_unk_9B = true;

    if (m_inputBehavior & 8) {
        if (GetCharacter(state->m_unk_48)->is(2)) {
            static_cast<gameswf::sprite_instance *>(GetCharacter(state->m_unk_48))->m_unk_EA = true;
        }
    }

    m_character = GetCharacter(state->m_unk_48);

    if (!(m_inputBehavior & 0x40)) {
        GotoFrame(GetCharacter(state->m_unk_48), "show", true);
    }

    if (m_inputBehavior & 1)
        SetFocusDefault();

    state->Show();
    state->GotFocus();
    state->m_unk_58 = 1;
}


static void fs_callback(gameswf::character *, const char *, const char *)
{
}

static void fscommand_callback_handler(gameswf::character *character, const char *command, const char *args)
{
    RenderFX::EventListener *listener = character->gameswf::as_object::m_smart_ptr_proxy->m_renderFX->m_unk_FC;
    if (listener)
        listener->OnFSCommand(command, args);
}
