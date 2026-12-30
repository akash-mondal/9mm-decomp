#include "game/RenderFX.h"
#include "gameswf/array.h"
#include "gameswf/bitmap_glyph_texture_cache.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/character.h"
#include "gameswf/cxform.h"
#include "gameswf/default_bitmap_glyph_provider.h"
#include "gameswf/glyph_provider.h"
#include "gameswf/matrix.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/player.h"
#include "gameswf/player_context.h"
#include "gameswf/root.h"
#include "gameswf/sprite_instance.h"
#include "gameswf/texture_cache.h"
#include "gameswf/tu_string.h"
#include <float.h>
#include <string.h>

extern void* g_00514270;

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

static inline float ClampFinite(float v)
{
    if (!(v >= -FLT_MAX && v <= FLT_MAX)) {
        return 0.0f;
    }
    return v;
}

gameswf::character* RenderFX::DepthSearch(int level)
{
    gameswf::array<int>& levelOffsets = *reinterpret_cast<gameswf::array<int>*>(&m_depthSearchData.m_unk_0);
    int* offsets = reinterpret_cast<int*>(const_cast<char*>(levelOffsets.m_unk_0));
    int start = offsets[level];
    int end;
    int nextLevelStart = m_depthSearchData.m_unk_10.m_unk_4;
    if (level + 1 < levelOffsets.m_unk_4) {
        end = offsets[level + 1];
    } else {
        end = nextLevelStart;
    }
    levelOffsets.push_back(nextLevelStart);

    const char* lastPath = 0;
    const char* lastDot = 0;
    RenderFX::DepthSearchEntry* entries = reinterpret_cast<RenderFX::DepthSearchEntry*>(
        const_cast<char*>(m_depthSearchData.m_unk_10.m_unk_0));

    for (int i = start; i < end; ++i) {
        RenderFX::DepthSearchEntry& entry = entries[i];
        const char* path = reinterpret_cast<const char*>(entry.m_unk_4);
        if (!path) {
            return 0;
        }
        if (path != lastPath) {
            lastDot = strchr(path, '.');
            lastPath = path;
            if (!lastDot) {
                lastDot = path + strlen(path);
            }
        }

        gameswf::character* ch = reinterpret_cast<gameswf::character*>(entry.m_unk_0);
        int nameLen = TuStringLength(ch->m_tu_string) - 1;
        size_t partLen = static_cast<size_t>(lastDot - path);
        const char* nextPath = path;
        if (static_cast<unsigned int>(nameLen) == partLen && strncmp(TuStringCStr(ch->m_tu_string), path, partLen) == 0) {
            if (*lastDot == '\0') {
                return ch;
            }
            nextPath = lastDot + 1;
        }

        if (ch->is(2)) {
            gameswf::sprite_instance* sprite = static_cast<gameswf::sprite_instance*>(ch);
            int childCount = sprite->m_display_list.m_unk_4;
            gameswf::character** children = reinterpret_cast<gameswf::character**>(sprite->m_display_list.m_unk_0);
            for (int c = 0; c < childCount; ++c) {
                RenderFX::DepthSearchEntry childEntry;
                childEntry.m_unk_0 = reinterpret_cast<int>(children[c]);
                childEntry.m_unk_4 = reinterpret_cast<int>(nextPath);
                m_depthSearchData.m_unk_10.push_back(childEntry);
            }
        }
    }

    offsets = reinterpret_cast<int*>(const_cast<char*>(levelOffsets.m_unk_0));
    if (offsets[levelOffsets.m_unk_4 - 1] == m_depthSearchData.m_unk_10.m_unk_4) {
        return 0;
    }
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
    m.m_unk_0 = 1.0f;
    m.m_unk_4 = 0.0f;
    m.m_unk_8 = 0.0f;
    m.m_unk_C = 0.0f;
    m.m_unk_10 = 1.0f;
    m.m_unk_14 = 0.0f;

    float fx = static_cast<float>(x) * 20.0f;
    float fy = static_cast<float>(y) * 20.0f;
    m.m_unk_8 = ClampFinite(fy * m.m_unk_4 + fx + m.m_unk_8);
    m.m_unk_14 = ClampFinite(fx * m.m_unk_C + fy * m.m_unk_10 + m.m_unk_14);

    float rot = cur->get_rotation();
    float a = cur->m_unk_0;
    float b = cur->m_unk_4;
    float c = cur->m_unk_C;
    float d = cur->m_unk_10;
    float sx = __builtin_sqrtf(a * a + b * b);
    if (d * a - b * c < 0.0f) {
        sx = -sx;
    }
    float sy = __builtin_sqrtf(d * d + c * c);
    m.set_scale_rotation(sx, sy, rot);
    ch->set_matrix(m);
}

void RenderFX::ForceTexturesToVRAM(bool force, gameswf::player_context* ctx)
{
    gameswf::matrix identityMatrix;
    identityMatrix.m_unk_0 = 1.0f;
    identityMatrix.m_unk_4 = 0.0f;
    identityMatrix.m_unk_8 = 0.0f;
    identityMatrix.m_unk_C = 0.0f;
    identityMatrix.m_unk_10 = 1.0f;
    identityMatrix.m_unk_14 = 0.0f;

    float boundsRect[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float uvRect[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

    if (!ctx) {
        ctx = s_default_context;
    }

    if (ctx->m_glyph_provider->m_texture_cache) {
        ctx->m_glyph_provider->m_texture_cache->m_unk_34.m_traits_info->layout();
    }

    if (ctx->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache) {
        ctx->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache->m_unk_34.m_traits_info->layout();
    }

    gameswf::player** players = reinterpret_cast<gameswf::player**>(const_cast<char*>(ctx->m_unk_14.m_unk_0));
    for (int i = 0; i < ctx->m_unk_14.m_unk_4; ++i) {
        gameswf::player* pl = players[i];
        if (force) {
            pl->get_root()->begin_display();
        }
        gameswf::movie_def_impl* movieDef = pl->get_root()->m_unk_C.m_traits_info;
        int count = movieDef->m_unk_9C.m_unk_4;
        gameswf::bitmap_info** items = reinterpret_cast<gameswf::bitmap_info**>(const_cast<char*>(movieDef->m_unk_9C.m_unk_0));
        for (int j = 0; j < count; ++j) {
            items[j]->layout();
            if (force) {
                typedef void (*DrawFn)(void*, const void*, void*, const void*, const void*, int);
                (*reinterpret_cast<DrawFn**>(g_00514270))[0x7C / 4](g_00514270, &identityMatrix, items[j], boundsRect, uvRect, -1);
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
        const char* callback = 0;
        switch (ev.m_unk_8) {
        case 0: callback = "on_focus_in"; break;
        case 1: callback = "on_focus_out"; break;
        case 2: callback = "on_clicked"; break;
        case 4: callback = "onPress"; break;
        case 6: callback = "onRelease"; break;
        case 7: callback = "onReleaseOutside"; break;
        case 8: callback = "onRollOver"; break;
        case 9: callback = "onRollOut"; break;
        case 10: callback = "onDragOver"; break;
        case 11: callback = "onDragOut"; break;
        default: return;
        }
        InvokeASCallback(ev.m_character, callback, 0, 0);
    }
}

void RenderFX::SetFocus(gameswf::character* ch, int controllerIndex)
{
    RenderFX::Controller* controllers = &m_controller;
    gameswf::character* prev = controllers[controllerIndex].m_unk_10.m_traits_info;
    if (prev == ch) {
        return;
    }

    if ((m_inputBehavior & 0x40) == 0 && prev && prev->is(2)) {
        if (static_cast<gameswf::sprite_instance*>(prev)->m_unk_EA) {
            GotoFrame(prev, "focus_out", true);
            RenderFX::Event ev;
            ev.m_character = prev;
            ev.m_name = TuStringCStr(prev->m_tu_string);
            ev.m_unk_8 = 1;
            ev.m_unk_C = 0;
            ev.m_unk_10 = 0;
            ev.m_unk_14 = 0;
            ev.m_unk_18 = 0;
            ev.m_unk_1C = 0;
            ev.m_unk_20 = controllerIndex;
            ev.m_unk_24 = false;
            ev.m_unk_25 = false;
            SendEvent(ev);
        }
    }

    controllers[controllerIndex].m_unk_10.set_ref(ch);

    if ((m_inputBehavior & 0x40) == 0 && ch) {
        RenderFX::Event ev;
        ev.m_character = ch;
        ev.m_name = TuStringCStr(ch->m_tu_string);
        ev.m_unk_8 = 0;
        ev.m_unk_C = 0;
        ev.m_unk_10 = 0;
        ev.m_unk_14 = 0;
        ev.m_unk_18 = 0;
        ev.m_unk_1C = 0;
        ev.m_unk_20 = controllerIndex;
        ev.m_unk_24 = false;
        ev.m_unk_25 = false;
        if (m_unk_FC->CanHandleEvent(ev)) {
            GotoFrame(ch, "focus_in", true);
            SendEvent(ev);
        } else {
            controllers[controllerIndex].m_unk_10.set_ref(0);
        }
    }
}
