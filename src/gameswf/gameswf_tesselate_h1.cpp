// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Based on public-domain gameswf (r1714) where applicable.

#include "gameswf/tesselator_accepter.h"
#include "gameswf/triangle_intersector.h"
#include "gameswf/array.h"
#include "functions.h"

namespace gameswf {

static struct {
    double slot[8192][3];
    int count;
} s_tesselator_accepter_allocator;

void tesselator_accepter::add_point(point &p)
{
    double y = p.m_unk_4;
    int idx = s_tesselator_accepter_allocator.count;
    double *slot = s_tesselator_accepter_allocator.slot[idx];
    slot[0] = p.m_unk_0;
    slot[1] = y;
    slot[2] = 0.0;
    s_tesselator_accepter_allocator.count = idx + 1;
    if (m_unk_34) {
        m_unk_4.push_back(point(static_cast<float>(slot[0]), static_cast<float>(slot[1])));
    } else {
        gluTessVertex(m_glUtesselator, slot, slot);
    }
}

void tesselator_accepter::init()
{
    s_tesselator_accepter_allocator.count = 0;
    m_unk_4.clear();
    m_unk_14.clear();
    m_unk_24.clear();
}

void tesselator_accepter::end_shape(array<point> &out_points, array<unsigned short> &out_indices)
{
    gluTessEndPolygon(m_glUtesselator);
    if (m_unk_35) {
        out_points = m_unk_14;
    } else {
        out_points = m_unk_14;
        out_indices = m_unk_24;
    }
    m_unk_14.clear();
}

void tesselator_accepter::callback_end_strip(tesselator_accepter *self)
{
    if (self->m_unk_4.size() == 0)
        return;

    if (self->m_unk_14.size() > 0) {
        point last = self->m_unk_14.back();
        self->m_unk_14.push_back(last);
    }

    switch (self->m_unk_0) {
    case 4: // GL_TRIANGLES
        if (self->m_unk_14.size() > 0)
            self->m_unk_14.push_back(self->m_unk_4[0]);
        for (int g = 0; g < self->m_unk_4.size(); g += 3) {
            if (g > 0) {
                point last = self->m_unk_14.back();
                self->m_unk_14.push_back(last);
                self->m_unk_14.push_back(self->m_unk_4[g]);
            }
            self->m_unk_14.push_back(self->m_unk_4[g]);
            self->m_unk_14.push_back(self->m_unk_4[g + 1]);
            self->m_unk_14.push_back(self->m_unk_4[g + 2]);
        }
        break;
    case 5: // GL_TRIANGLE_STRIP
        if (self->m_unk_14.size() > 0)
            self->m_unk_14.push_back(self->m_unk_4[0]);
        self->m_unk_14.append(self->m_unk_4);
        break;
    case 6: // GL_TRIANGLE_FAN
        if (self->m_unk_14.size() > 0)
            self->m_unk_14.push_back(self->m_unk_4[1]);
        if (self->m_unk_4.size() > 3) {
            self->m_unk_14.push_back(self->m_unk_4[1]);
            self->m_unk_14.push_back(self->m_unk_4[0]);
            self->m_unk_14.push_back(self->m_unk_4[2]);
            self->m_unk_14.push_back(self->m_unk_4[3]);
            for (int k = 4; k < self->m_unk_4.size(); ++k) {
                self->m_unk_14.push_back(self->m_unk_4[0]);
                self->m_unk_14.push_back(self->m_unk_4[k]);
            }
        }
        break;
    default:
        break;
    }
}

void tesselator_accepter::callback_end_tris(tesselator_accepter *self)
{
    unsigned short base = static_cast<unsigned short>(self->m_unk_14.size());

    switch (self->m_unk_0) {
    case 2: // GL_LINE_LOOP
        self->m_unk_14.append(self->m_unk_4);
        self->m_unk_14.push_back(self->m_unk_4[0]);
        break;
    case 3: // GL_LINE_STRIP
        self->m_unk_14.append(self->m_unk_4);
        break;
    case 4: // GL_TRIANGLES
        self->m_unk_14.append(self->m_unk_4);
        for (int i = 0; i < self->m_unk_4.size(); ++i)
            self->m_unk_24.push_back(base + i);
        break;
    case 5: { // GL_TRIANGLE_STRIP
        self->m_unk_14.append(self->m_unk_4);
        int lo = base - 2;
        int mid = base - 1;
        for (int j = 2; j < self->m_unk_4.size(); ++j) {
            self->m_unk_24.push_back(lo + j);
            self->m_unk_24.push_back(mid + j);
            self->m_unk_24.push_back(base + j);
        }
        break;
    }
    case 6: { // GL_TRIANGLE_FAN
        self->m_unk_14.append(self->m_unk_4);
        int j = 2;
        for (; j < self->m_unk_4.size(); ++j) {
            int mid = base - 1;
            self->m_unk_24.push_back(static_cast<int>(base));
            self->m_unk_24.push_back(mid + j);
            self->m_unk_24.push_back(base + j);
        }
        break;
    }
    default:
        break;
    }
}

tesselator_accepter::~tesselator_accepter()
{
    gluDeleteTess(m_glUtesselator);
}

tesselator_accepter::tesselator_accepter(bool strip, bool direct, bool winding_abs_geq_two)
    : m_unk_4()
    , m_unk_14()
    , m_unk_24()
    , m_unk_34(direct)
    , m_unk_35(strip)
{
    m_glUtesselator = gluNewTess();
    gluTessProperty(m_glUtesselator, 100140, winding_abs_geq_two ? 100134.0 : 100130.0);
    gluTessProperty(m_glUtesselator, 100141, direct ? 1.0 : 0.0);
    gluTessCallback(m_glUtesselator, 100106, reinterpret_cast<void (*)()>(&tesselator_accepter::callback_begin));
    gluTessCallback(m_glUtesselator, 100107, reinterpret_cast<void (*)()>(&tesselator_accepter::callback_vertex));
    gluTessCallback(m_glUtesselator, 100111, reinterpret_cast<void (*)()>(&tesselator_accepter::callback_combine));
    gluTessCallback(m_glUtesselator, 100109, reinterpret_cast<void (*)()>(&tesselator_accepter::callback_error));
    gluTessCallback(m_glUtesselator, 100108, reinterpret_cast<void (*)()>(strip ? &tesselator_accepter::callback_end_strip : &tesselator_accepter::callback_end_tris));
}

void tesselator_accepter::callback_vertex(const void *vertex, tesselator_accepter *self)
{
    const double *v = static_cast<const double *>(vertex);
    self->m_unk_4.push_back(point(static_cast<float>(v[0]), static_cast<float>(v[1])));
}

void tesselator_accepter::callback_combine(double *coords, void **data, float *weight, void **out_data, tesselator_accepter *self)
{
    (void)data;
    (void)weight;
    (void)self;
    int idx = s_tesselator_accepter_allocator.count;
    double *slot = s_tesselator_accepter_allocator.slot[idx];
    slot[0] = 0.0;
    slot[1] = 0.0;
    slot[2] = 0.0;
    s_tesselator_accepter_allocator.count = idx + 1;
    slot[0] = coords[0];
    slot[1] = coords[1];
    slot[2] = coords[2];
    *out_data = slot;
}

static inline float tri_cross(const point *t)
{
    return (t[1].m_unk_4 - t[0].m_unk_4) * (t[2].m_unk_0 - t[0].m_unk_0) -
           (t[1].m_unk_0 - t[0].m_unk_0) * (t[2].m_unk_4 - t[0].m_unk_4);
}

void triangle_intersector::process(point *tri1, point *tri2, array<point> &out)
{
    m_tesselator_accepter->init();
    m_tesselator_accepter->begin_shape();
    const float ay1 = tri1[1].m_unk_4;
    const float ay0 = tri1[0].m_unk_4;
    const float ax1 = tri1[1].m_unk_0;
    const float ax0 = tri1[0].m_unk_0;
    const float ay2 = tri1[2].m_unk_4;
    const float ax2 = tri1[2].m_unk_0;
    const float by1 = tri2[1].m_unk_4;
    const float by0 = tri2[0].m_unk_4;
    const float bx1 = tri2[1].m_unk_0;
    const float bx0 = tri2[0].m_unk_0;
    const float by2 = tri2[2].m_unk_4;
    const float bx2 = tri2[2].m_unk_0;
    const float cross = ((ay1 - ay0) * (ax2 - ax0) - (ax1 - ax0) * (ay2 - ay0)) * ((by1 - by0) * (bx2 - bx0) - (bx1 - bx0) * (by2 - by0));
    gluTessBeginContour(m_tesselator_accepter->m_glUtesselator);
    for (int i = 0; i < 3; ++i)
        m_tesselator_accepter->add_point(tri1[i]);
    gluTessEndContour(m_tesselator_accepter->m_glUtesselator);

    gluTessBeginContour(m_tesselator_accepter->m_glUtesselator);
    if (cross >= 0.0f) {
        for (int i = 0; i < 3; ++i)
            m_tesselator_accepter->add_point(tri2[i]);
    } else {
        for (int i = 2; i >= 0; --i)
            m_tesselator_accepter->add_point(tri2[i]);
    }
    gluTessEndContour(m_tesselator_accepter->m_glUtesselator);

    array<unsigned short> indices;
    m_tesselator_accepter->end_shape(out, indices);
}

triangle_intersector::triangle_intersector()
    : m_tesselator_accepter(new (static_cast<swf::MemHint>(0)) tesselator_accepter(true, false, true))
{
}

} // namespace gameswf
