#include "game/render_handler_glitch.h"
#include "game/BufferedRenderer.h"
#include "game/bitmap_info_ogl.h"
#include "glitch/video/ITexture.h"

struct Point2D {
    float x;
    float y;
};

struct MeshVertex {
    float u;
    float v;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    float x;
    float y;
    float z;
};

void render_handler_glitch::fill_style::apply(
    glitch::video::IVideoDriver* driver,
    BufferedRenderer& renderer,
    const gameswf::matrix& mat,
    float z,
    const gameswf::point* coords,
    Vertex* outVerts,
    int count) const
{
    (void)driver;
    bitmap_info_ogl* bi = static_cast<bitmap_info_ogl*>(m_bitmap_info);
    unsigned char r = m_unk_4;
    unsigned char g = m_unk_5;
    unsigned char b = m_unk_6;
    unsigned char a = m_unk_7;

    const Point2D* pts = reinterpret_cast<const Point2D*>(coords);
    MeshVertex* verts = reinterpret_cast<MeshVertex*>(outVerts);

    if (m_unk_0 == 1) {
        bi->layout();
        renderer.setTexture(bi->m_unk_10);
        for (int i = 0; i < count; ++i) {
            verts[i].x = mat.m_unk_0 * pts[i].x + mat.m_unk_4 * pts[i].y + mat.m_unk_8;
            verts[i].y = mat.m_unk_C * pts[i].x + mat.m_unk_10 * pts[i].y + mat.m_unk_14;
            verts[i].z = z;
            verts[i].u = 0.0f;
            verts[i].v = 0.0f;
            verts[i].r = r;
            verts[i].g = g;
            verts[i].b = b;
            verts[i].a = a;
        }
    } else if (m_unk_0 == 2 || m_unk_0 == 3) {
        bi->layout();
        renderer.setTexture(bi->m_unk_10);
        if (bi->m_unk_10.get() != 0) {
            int wrap = (m_unk_0 != 2) ? 2 : 0;
            bi->m_unk_10->setWrap(static_cast<glitch::video::E_TEXTURE_CLAMP>(wrap));
        }

        float invWidth = 1.0f / static_cast<float>(m_bitmap_info->get_width());
        float invHeight = 1.0f / static_cast<float>(m_bitmap_info->get_height());
        float m00 = invWidth * m_matrix.m_unk_0;
        float m01 = invWidth * m_matrix.m_unk_4;
        float m02 = invWidth * m_matrix.m_unk_8;
        float m10 = invHeight * m_matrix.m_unk_C;
        float m11 = invHeight * m_matrix.m_unk_10;
        float m12 = invHeight * m_matrix.m_unk_14;

        for (int i = 0; i < count; ++i) {
            float px = pts[i].x;
            float py = pts[i].y;
            verts[i].x = mat.m_unk_0 * px + mat.m_unk_4 * py + mat.m_unk_8;
            verts[i].y = mat.m_unk_C * px + mat.m_unk_10 * py + mat.m_unk_14;
            verts[i].z = z;
            verts[i].u = m00 * px + m01 * py + m02;
            verts[i].v = m10 * px + m11 * py + m12;
            verts[i].r = r;
            verts[i].g = g;
            verts[i].b = b;
            verts[i].a = a;
        }
    }
}
