// Based on public-domain gameswf (r1714) and:
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/as_value.h"
#include "gameswf/bitmap_glyph_provider.h"
#include "gameswf/bitmap_glyph_texture_cache.h"
#include "gameswf/default_bitmap_glyph_provider.h"
#include "gameswf/filter.h"
#include "gameswf/font.h"
#include "gameswf/glyph.h"
#include "gameswf/glyph_provider.h"
#include "gameswf/glyph_texture_cache.h"
#include "gameswf/player_context.h"
#include "gameswf/rect.h"
#include "gameswf/tu_string.h"
#include "functions.h"
#include <cstring>

namespace gameswf {

void removeHTML(tu_string &str)
{
    const char *begin = str.c_str();
    const char *close_tag = std::strstr(begin, "</");
    if (str.length() < 0)
        return;

    for (const char *p = close_tag; p > --begin; --p) {
        if (*p == '>') {
            const char *start = p + 1;
            int out_len = static_cast<int>(close_tag - start);
            if (out_len > 0) {
                char buf[512];
                std::memcpy(buf, start, static_cast<size_t>(out_len));
                buf[out_len] = '\0';
                str = buf;
            } else {
                str = "";
            }
            return;
        }
    }
}

bool preload_glyph_codes(
    player_context *context,
    unsigned short *codes,
    int count,
    font *fnt,
    int fontsize,
    const filter *flt)
{
    glyph g;
    g.m_unk_0 = 512.0f;
    g.m_bitmap_font_entity = NULL;
    g.m_unk_1E = 0xFFFF;
    g.m_unk_20 = 0;
    g.m_unk_22 = false;
    g.m_unk_1C = static_cast<unsigned short>(fontsize);

    for (int i = 0; i < count; ++i) {
        g.m_unk_20 = codes[i];
        if (!fnt->get_glyph(&g, codes[i], fontsize)) {
            continue;
        }

        glyph_texture_cache *glyph_cache =
            static_cast<glyph_texture_cache *>(context->m_glyph_provider->m_texture_cache);

        rect uv;
        if (glyph_cache != NULL) {
            if (g.m_unk_4.get_ptr() == glyph_cache->m_unk_34.get_ptr()) {
                glyph_texture_cache::filter_info fi;
                fi.m_unk_0 = 0;
                fi.m_unk_1 = 0;
                fi.m_unk_2 = 0;
                if (flt != NULL) {
                    if (flt->m_unk_0 == 2) {
                        float blur_x = flt->m_unk_20;
                        float blur_y = flt->m_unk_24;
                        int iblur_x = static_cast<int>(blur_x);
                        int iblur_y = static_cast<int>(blur_y);
                        fi.m_unk_0 = static_cast<unsigned char>((blur_x > blur_y) ? iblur_x : iblur_y);
                    } else if (flt->m_unk_0 <= 1) {
                        fi.m_unk_1 = static_cast<unsigned char>(static_cast<int>(flt->m_unk_20));
                        fi.m_unk_2 = static_cast<unsigned char>(static_cast<int>(flt->m_unk_24));
                    }
                }
                glyph_cache->get_glyph_region(g.m_unk_20, g.m_bitmap_font_entity, g.m_unk_1C, fi, uv);
            } else {
                bitmap_glyph_texture_cache *bitmap_cache =
                    context->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache;
                if (bitmap_cache != NULL) {
                    bitmap_cache->get_glyph_region(g.m_unk_20, g.m_bitmap_font_entity, g.m_unk_1C, uv);
                }
            }
        } else {
            bitmap_glyph_texture_cache *bitmap_cache =
                context->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache;
            if (bitmap_cache != NULL) {
                bitmap_cache->get_glyph_region(g.m_unk_20, g.m_bitmap_font_entity, g.m_unk_1C, uv);
            }
        }
    }

    return count != 0;
}

tu_string *as_value::to_tu_string() const
{
    if (m_unk_1 == 3 || m_unk_1 == 4) {
        return m_tu_string;
    }
    static tu_string s_dummy;
    return &s_dummy;
}

} // namespace gameswf
