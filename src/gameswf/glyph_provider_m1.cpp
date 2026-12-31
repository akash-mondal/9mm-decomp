// gameswf/glyph_provider_m1.cpp
#include "gameswf/glyph_provider.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/face_entity.h"
#include "gameswf/image_alpha.h"
#include "gameswf/membuf.h"
#include "gameswf/rect.h"
#include "gameswf/texture_cache.h"
#include "gameswf/tu_file.h"
#include "gameswf/tu_string.h"
#include <cstring>

extern "C" {
int FT_New_Face(int, const char *, long, void **);
int FT_New_Memory_Face(int, const unsigned char *, long, long, void **);
int FT_Set_Pixel_Sizes(void *, unsigned int, unsigned int);
int FT_Load_Char(void *, unsigned long, int);
}

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

extern bool get_fontfile(const char *, tu_string &, bool, bool);
extern void log_error(const char *, ...);

namespace render {
extern bitmap_info *create_bitmap_info_alpha(int, int, unsigned char *);
}

struct glyph_entity {
    smart_ptr<bitmap_info> m_bitmap; // +0x0
    float m_advance; // +0x4
    rect m_bounds; // +0x8
};

struct FT_GlyphSlotLite {
    char pad_0[0x18];
    int width; // +0x18
    int height; // +0x1C
    int horiBearingX; // +0x20
    int horiBearingY; // +0x24
    int horiAdvance; // +0x28
    char pad_2C[0x20];
    int bitmapRows; // +0x4C
    int bitmapWidth; // +0x50
};

struct FT_FaceLite {
    char pad_0[0x50];
    FT_GlyphSlotLite *glyph; // +0x50
};

bitmap_font_entity *glyph_provider::get_face_entity(const tu_string &fontname, bool is_bold, bool is_italic)
{
    m_tu_string = fontname;
    if (is_bold)
        m_tu_string += "B";
    if (is_italic)
        m_tu_string += "I";

    smart_ptr<face_entity> fe;
    if (m_unk_24.get(m_tu_string, &fe))
        return reinterpret_cast<bitmap_font_entity *>(fe.get_ptr());

    tu_string filename;
    const char *fontStr = (fontname.m_unk_0 != 0xff) ? fontname.m_unk_1 : fontname.m_unk_C;
    if (!get_fontfile(fontStr, filename, is_bold, is_italic)) {
        log_error("can't find font file '%s'\n", fontStr);
        return 0;
    }

    typedef hash<tu_string, smart_ptr<face_entity>, string_hash_functor<tu_string> > FaceHash;
    const char *fnStr = (filename.m_unk_0 != 0xff) ? filename.m_unk_1 : filename.m_unk_C;
    for (FaceHash::iterator it = m_unk_24.begin(); it != m_unk_24.end(); ++it) {
        face_entity *existing = it->second.get_ptr();
        const char *exStr = (existing->m_tu_string.m_unk_0 != 0xff) ? existing->m_tu_string.m_unk_1 : existing->m_tu_string.m_unk_C;
        if (&existing->m_tu_string == &filename || std::strcmp(exStr, fnStr) == 0) {
            smart_ptr<face_entity> ref(existing);
            m_unk_24.add(m_tu_string, ref);
            return reinterpret_cast<bitmap_font_entity *>(existing);
        }
    }

    void *face = 0;
    if (m_unk_8) {
        tu_file file(fnStr, "rb");
        if (file.m_unk_0) {
            file.m_unk_14(file.m_unk_0);
            int len = file.m_unk_18(file.m_unk_0);
            file.m_unk_10(0, file.m_unk_0);
            membuf *buf = new (swf::MEM_HINT_0) membuf();
            buf->resize(len);
            file.read_fully(buf, -1);
            FT_New_Memory_Face(m_unk_0, reinterpret_cast<const unsigned char *>(buf->m_unk_8), len, 0, &face);
            if (face) {
                face_entity *newFe = new (swf::MEM_HINT_0) face_entity(reinterpret_cast<FT_FaceRec_ *>(face), buf, filename);
                fe = newFe;
                m_unk_24.add(m_tu_string, fe);
                return reinterpret_cast<bitmap_font_entity *>(fe.get_ptr());
            }
            delete buf;
        }
        log_error("some error opening font '%s'\n", fnStr);
        return 0;
    }

    FT_New_Face(m_unk_0, fnStr, 0, &face);
    if (face) {
        face_entity *newFe = new (swf::MEM_HINT_0) face_entity(reinterpret_cast<FT_FaceRec_ *>(face), filename);
        fe = newFe;
        m_unk_24.add(m_tu_string, fe);
        return reinterpret_cast<bitmap_font_entity *>(fe.get_ptr());
    }

    log_error("some error opening font '%s'\n", fnStr);
    return 0;
}

bitmap_info *glyph_provider::get_char_image(unsigned short code, const tu_string &fontname, bool is_bold, bool is_italic, int fontsize, rect *bounds, float *advance)
{
    face_entity *fe = reinterpret_cast<face_entity *>(get_face_entity(fontname, is_bold, is_italic));
    if (!fe)
        return 0;

    int key = (fontsize << 16) | static_cast<unsigned int>(code);
    glyph_entity *ge = 0;
    int idx = fe->m_unk_28.find_index(key);
    if (idx >= 0) {
        ge = fe->m_unk_28.E(idx).second;
    } else {
        FT_Set_Pixel_Sizes(fe->m_ft_FaceRec_, 0, static_cast<unsigned int>(static_cast<int>(static_cast<float>(fontsize) * m_unk_4)));
        FT_FaceLite *face = reinterpret_cast<FT_FaceLite *>(fe->m_ft_FaceRec_);

        if (m_texture_cache) {
            if (FT_Load_Char(fe->m_ft_FaceRec_, code, 0))
                return 0;
            ge = new (swf::MEM_HINT_0) glyph_entity();
            int reqW = face->glyph->width / 64 + 2;
            int reqH = face->glyph->height / 64 + 2;
            texture_cache::get_region_size_requirement(reqW, reqH);
            ge->m_bounds.m_unk_4 = static_cast<float>((face->glyph->width + 128) / 64) / static_cast<float>(reqW);
            ge->m_bounds.m_unk_C = static_cast<float>((face->glyph->height + 128) / 64) / static_cast<float>(reqH);
        } else {
            if (FT_Load_Char(fe->m_ft_FaceRec_, code, 4))
                return 0;
            ge = new (swf::MEM_HINT_0) glyph_entity();
            image_alpha *img = draw_bitmap(*reinterpret_cast<const FT_Bitmap_ *>(&face->glyph->bitmapRows));
            bitmap_info *bi = render::create_bitmap_info_alpha(img->m_unk_C, img->m_unk_10, img->m_unk_8);
            ge->m_bitmap = bi;
            delete img;
            ge->m_bounds.m_unk_4 = static_cast<float>(face->glyph->bitmapWidth) / static_cast<float>(ge->m_bitmap->get_width());
            ge->m_bounds.m_unk_C = static_cast<float>(face->glyph->bitmapRows) / static_cast<float>(ge->m_bitmap->get_height());
        }

        float offsetX = 0.0f;
        if (face->glyph->width >= 1)
            offsetX = static_cast<float>(face->glyph->horiBearingX - 64) / static_cast<float>(face->glyph->width + 128);
        ge->m_bounds.m_unk_0 = offsetX;

        float offsetY = 0.0f;
        if (face->glyph->height >= 1)
            offsetY = static_cast<float>(face->glyph->horiBearingY + 64) / static_cast<float>(face->glyph->height + 128);
        ge->m_bounds.m_unk_8 = offsetY;

        ge->m_bounds.m_unk_0 = -ge->m_bounds.m_unk_4 * ge->m_bounds.m_unk_0;
        ge->m_bounds.m_unk_8 = ge->m_bounds.m_unk_8 * ge->m_bounds.m_unk_C;
        ge->m_advance = static_cast<float>(face->glyph->horiAdvance) * (16.0f / static_cast<float>(fontsize));
        fe->m_unk_28.add(key, ge);
    }

    *bounds = ge->m_bounds;
    *advance = ge->m_advance;
    return m_texture_cache ? m_texture_cache->m_unk_34.get_ptr() : ge->m_bitmap.get_ptr();
}

}
