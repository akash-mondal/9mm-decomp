// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "gameswf/glyph_texture_cache.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/face_entity.h"
#include "gameswf/filter.h"
#include "gameswf/filter_engine.h"
#include "gameswf/glyph_provider.h"
#include "gameswf/rect.h"
#include "globals.h"
#include "functions.h"
#include <cmath>
#include <cstdlib>
#include <cstring>

struct FT_Bitmap_Compat {
    int rows; // +0x0
    int width; // +0x4
    int pitch; // +0x8
    unsigned char *buffer; // +0xC
    short num_grays; // +0x10
    char pixel_mode; // +0x12
    char palette_mode; // +0x13
    void *palette; // +0x14
};

struct FT_GlyphSlot_Compat {
    char pad_0[0x4C];
    FT_Bitmap_Compat bitmap; // +0x4C
};

struct FT_Face_Compat {
    char pad_0[0x54];
    FT_GlyphSlot_Compat *glyph; // +0x54
};

extern "C" {
void FT_Bitmap_New(FT_Bitmap_Compat *);
int FT_Bitmap_Convert(int, const FT_Bitmap_Compat *, FT_Bitmap_Compat *, int);
int FT_Bitmap_Done(int, FT_Bitmap_Compat *);
int FT_Set_Pixel_Sizes(void *, unsigned int, unsigned int);
int FT_Load_Char(void *, unsigned long, int);
}

namespace gameswf {

static float approx_sqrt_factor(float f)
{
    const float scaled = static_cast<float>(static_cast<double>(f) * 255.0);
    const int idx = scaled >= 0.0f ? (scaled < 255.0f ? static_cast<int>(scaled) : 255) : 0;
    return static_cast<float>(static_cast<double>(sqrt_table[idx]) / 255.0);
}

bool glyph_texture_cache::add_glyph_region(
    unsigned short code,
    void *face_arg,
    int font_size,
    filter_info &filter,
    bool used_only)
{
    face_entity *face = static_cast<face_entity *>(face_arg);
    const float scale = reinterpret_cast<glyph_provider *>(m_unk_50)->m_unk_4;
    const unsigned char filter_blur = filter.m_unk_0;
    const unsigned char filter_x = filter.m_unk_1;
    const unsigned char filter_y = filter.m_unk_2;
    const unsigned char scaled_y = static_cast<unsigned char>(static_cast<int>(static_cast<float>(filter_y) * scale));
    const unsigned char scaled_blur = static_cast<unsigned char>(static_cast<int>(static_cast<float>(filter_blur) * scale));
    const unsigned char scaled_x = static_cast<unsigned char>(static_cast<int>(static_cast<float>(filter_x) * scale));

    unsigned char *const lock_base = reinterpret_cast<unsigned char *>(lock());
    FT_Set_Pixel_Sizes(
        face->m_ft_FaceRec_,
        0,
        static_cast<unsigned int>(static_cast<int>(static_cast<float>(font_size) * scale)));
    if (FT_Load_Char(face->m_ft_FaceRec_, code, 4) != 0)
        return false;

    FT_GlyphSlot_Compat *glyph = reinterpret_cast<FT_Face_Compat *>(face->m_ft_FaceRec_)->glyph;
    const bool mono = glyph->bitmap.pixel_mode == 1;
    FT_Bitmap_Compat converted;
    FT_Bitmap_Compat *bmp;
    if (mono) {
        FT_Bitmap_New(&converted);
        FT_Bitmap_Convert(reinterpret_cast<glyph_provider *>(m_unk_50)->m_unk_0, &reinterpret_cast<FT_Face_Compat *>(face->m_ft_FaceRec_)->glyph->bitmap, &converted, 1);
        const int count = converted.width * converted.rows;
        for (int i = 0; i < count; ++i)
            converted.buffer[i] = static_cast<unsigned char>(static_cast<int>(converted.buffer[i]) * 255);
        bmp = &converted;
    } else {
        bmp = &glyph->bitmap;
    }


    const unsigned char scaled_blur = static_cast<unsigned char>(static_cast<int>(static_cast<float>(filter_blur) * scale));
    int region_w = bmp->pitch + 2;
    int region_h = bmp->rows + 2;
    if (scaled_blur != 0) {
        region_w += static_cast<int>(scaled_blur) * 2 + 2;
        region_h += static_cast<int>(scaled_blur) * 2 + 2;
    } else if (scaled_y != 0 || scaled_x != 0) {
        region_w += static_cast<int>(scaled_x) * 2 + 2;
        region_h += static_cast<int>(scaled_y) * 2 + 2;
    }
    texture_cache::get_region_size_requirement(region_w, region_h);

    const region *r = used_only
        ? find_used_region(region_w, region_h)
        : find_available_region(region_w, region_h);
    if (!r)
        return false;

    region *mut_r = const_cast<region *>(r);
    unsigned long long &clock = *reinterpret_cast<unsigned long long *>(&m_unk_0);
    *reinterpret_cast<unsigned long long *>(&mut_r->m_unk_0) = clock++;

    key k;
    k.m_unk_0 = reinterpret_cast<int>(face_arg);
    k.m_unk_8 = (static_cast<unsigned int>(filter.m_unk_1) << 16)
              | (static_cast<unsigned int>(filter.m_unk_2) << 8)
              | static_cast<unsigned int>(filter.m_unk_0);
    k.m_unk_4 = static_cast<unsigned int>(code) | (static_cast<unsigned int>(font_size & 0xff) << 16);
    k.m_unk_C = 0;
    m_unk_30[k] = mut_r;

    rect bounds;
    get_region_bounds(r, bounds);
    const int bpp = m_unk_38;
    const float fbpp = static_cast<float>(bpp);
    const int tex_w = m_unk_34->get_width();
    const int clear_off = static_cast<int>(
        bounds.m_unk_8 * static_cast<float>(tex_w) * fbpp + bounds.m_unk_0 * fbpp);
    const int stride = m_unk_34->get_width() * bpp;

    const float dst_y = bounds.m_unk_8 + 1.0f;
    const int tex_w2 = m_unk_34->get_width();
    unsigned char *clear_ptr = lock_base + clear_off;
    const int dst_off = static_cast<int>(
        dst_y * static_cast<float>(tex_w2) * fbpp + (bounds.m_unk_0 + 1.0f) * fbpp);
    unsigned char *dst_ptr = lock_base + dst_off;
    for (int i = 0; i < region_h; ++i) {
        std::memset(clear_ptr, 0, static_cast<size_t>(region_w * bpp));
        clear_ptr += stride;
    }

    unsigned char *src = bmp->buffer;
    int src_stride = bmp->pitch;
    int src_w = bmp->width;
    int src_h = bmp->rows;

    if (scaled_blur != 0) {
        m_unk_40.resize(region_w * region_h);
        std::memset(&m_unk_40[0], 0, static_cast<size_t>(m_unk_40.size()));

        const int radius = static_cast<int>(scaled_blur);
        const float diam = static_cast<float>(radius) + static_cast<float>(radius);
        for (int ky = radius * 2 + 1, oy = radius + 1; ky >= 0; --ky, --oy) {
            for (int kx = radius * 2 + 1, ox = radius + 1; kx >= 0; --kx, --ox) {
                unsigned char *src_row = bmp->buffer;
                unsigned char *dst_row = &m_unk_40[0] + ky * region_w + kx;
                const int abs_ox = (ox < 0) ? -ox : ox;
                const int abs_oy = (oy < 0) ? -oy : oy;
                const float raw = (diam - static_cast<float>(abs_ox) - static_cast<float>(abs_oy)) / diam;
                const double clamped = fmin(fmax(static_cast<double>(raw * 255.0f), 0.0), 255.0);
                const float factor = static_cast<float>(static_cast<float>(sqrt_table[static_cast<int>(clamped)]) / 255.0f);
                for (int row = 0; row < bmp->rows; ++row) {
                    for (int col = 0; col < bmp->width; ++col) {
                        int val = static_cast<int>(static_cast<float>(src_row[col]) * factor);
                        if (val >= 255)
                            val = 255;
                        int old_val = dst_row[col];
                        if (old_val < val)
                            old_val = val;
                        dst_row[col] = static_cast<unsigned char>(old_val);
                    }
                    src_row += bmp->pitch;
                    dst_row += region_w;
                }
            }
        }
        src_stride = region_w;
        src_w = region_w - 1;
        src_h = region_h - 1;
        src = &m_unk_40[0];
    } else if (scaled_y != 0 || scaled_x != 0) {
        const int sy = static_cast<int>(scaled_y);
        const int sx = static_cast<int>(scaled_x);
        const int half_size = (region_h + sy * 2) * (region_w + sx * 2);
        m_unk_40.resize(half_size * 2);
        std::memset(&m_unk_40[0], 0, static_cast<size_t>(m_unk_40.size()));

        filter_engine::raster copy_src;
        copy_src.m_unk_18 = 1;
        copy_src.m_unk_0 = reinterpret_cast<int>(bmp->buffer);
        copy_src.m_unk_8 = 0;
        copy_src.m_unk_4 = 0;
        copy_src.m_unk_14 = bmp->pitch;
        copy_src.m_unk_C = bmp->width;
        copy_src.m_unk_10 = bmp->rows;

        filter_engine::raster copy_dst;
        copy_dst.m_unk_18 = 1;
        copy_dst.m_unk_0 = reinterpret_cast<int>(&m_unk_40[0]);
        copy_dst.m_unk_4 = sx;
        copy_dst.m_unk_8 = sy;
        copy_dst.m_unk_C = region_w - 1;
        copy_dst.m_unk_10 = region_h - 1;
        copy_dst.m_unk_14 = region_w;
        filter_engine::copy(copy_src, copy_dst);

        gameswf::filter blur;
        blur.m_unk_0 = 1;
        blur.m_unk_20 = static_cast<float>(scaled_x);
        blur.m_unk_24 = static_cast<float>(scaled_y);
        blur.m_unk_28 = 1;

        filter_engine::params p;
        p.m_unk_0 = reinterpret_cast<int>(&blur);
        p.m_unk_4.m_unk_0 = reinterpret_cast<int>(&m_unk_40[0]);
        p.m_unk_4.m_unk_4 = 0;
        p.m_unk_4.m_unk_8 = 0;
        p.m_unk_4.m_unk_C = region_w - 1;
        p.m_unk_4.m_unk_10 = region_h - 1;
        p.m_unk_4.m_unk_14 = region_w;
        p.m_unk_4.m_unk_18 = 1;
        p.m_unk_20.m_unk_0 = reinterpret_cast<int>(&m_unk_40[0] + half_size);
        p.m_unk_20.m_unk_4 = 0;
        p.m_unk_20.m_unk_8 = 0;
        p.m_unk_20.m_unk_C = region_w - 1;
        p.m_unk_20.m_unk_10 = region_h - 1;
        p.m_unk_20.m_unk_14 = region_w;
        p.m_unk_20.m_unk_18 = 1;
        filter_engine::apply(p);

        src_stride = region_w;
        src_w = region_w - 1;
        src_h = region_h - 1;
        src = &m_unk_40[0] + half_size;
    }

    for (int y = 0; y < src_h; ++y) {
        if (bpp == 1) {
            std::memcpy(dst_ptr, src, static_cast<size_t>(src_w));
        } else {
            unsigned char *d = dst_ptr;
            for (int x = 0; x < src_w; ++x) {
                d[0] = 0xff;
                d[1] = 0xff;
                d[2] = 0xff;
                d[3] = src[x];
                d += 4;
            }
        }
        dst_ptr += stride;
        src += src_stride;
    }

    if (mono)
        FT_Bitmap_Done(reinterpret_cast<glyph_provider *>(m_unk_50)->m_unk_0, &converted);
    return true;
}

} // namespace gameswf
