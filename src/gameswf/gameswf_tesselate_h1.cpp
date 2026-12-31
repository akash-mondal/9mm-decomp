// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Based on public-domain gameswf (r1714) where applicable.

#include "gameswf/tesselator_accepter.h"
#include "gameswf/triangle_intersector.h"
#include "gameswf/tesselate/fill_segment.h"
#include "gameswf/tesselate/trapezoid.h"
#include "gameswf/tesselate/trapezoid_accepter.h"
#include "functions.h"

namespace gameswf {

static struct {
    double slot[8192][3];
    int count;
} s_tesselator_accepter_allocator;

namespace tesselate {
static array<fill_segment> s_current_segments;
static trapezoid_accepter *s_accepter;
static array<point> s_current_path;
int compare_segment_x(const void *a, const void *b)
{
    const fill_segment *sa = static_cast<const fill_segment *>(a);
    const fill_segment *sb = static_cast<const fill_segment *>(b);
    float xa = *reinterpret_cast<const float *>(&sa->m_unk_0);
    float xb = *reinterpret_cast<const float *>(&sb->m_unk_0);
    if (xa < xb) return -1;
    if (xa > xb) return 1;
    return 0;
}
void output_current_segments();
}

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
        if (self->m_unk_4.size() > 0)
            self->m_unk_14.push_back(self->m_unk_4[0]);
        break;
    case 3: // GL_LINE_STRIP
        self->m_unk_14.append(self->m_unk_4);
        break;
    case 4: // GL_TRIANGLES
        self->m_unk_14.append(self->m_unk_4);
        for (int i = 0; i < self->m_unk_4.size(); ++i)
            self->m_unk_24.push_back(static_cast<unsigned short>(base + i));
        break;
    case 5: // GL_TRIANGLE_STRIP
        self->m_unk_14.append(self->m_unk_4);
        for (int k = 0; k + 2 < self->m_unk_4.size(); ++k) {
            self->m_unk_24.push_back(static_cast<unsigned short>(base + k));
            self->m_unk_24.push_back(static_cast<unsigned short>(base + k + 1));
            self->m_unk_24.push_back(static_cast<unsigned short>(base + k + 2));
        }
        break;
    case 6: // GL_TRIANGLE_FAN
        self->m_unk_14.append(self->m_unk_4);
        for (int k = 0; k + 2 < self->m_unk_4.size(); ++k) {
            self->m_unk_24.push_back(base);
            self->m_unk_24.push_back(static_cast<unsigned short>(base + 1 + k));
            self->m_unk_24.push_back(static_cast<unsigned short>(base + 2 + k));
        }
        break;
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
    gluTessBeginContour(m_tesselator_accepter->m_glUtesselator);
    for (int i = 0; i < 3; ++i)
        m_tesselator_accepter->add_point(tri1[i]);
    gluTessEndContour(m_tesselator_accepter->m_glUtesselator);

    gluTessBeginContour(m_tesselator_accepter->m_glUtesselator);
    if (tri_cross(tri1) * tri_cross(tri2) >= 0.0f) {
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

namespace tesselate {

void end_shape()
{
    output_current_segments();
    s_accepter = NULL;
    s_current_path.clear();
    s_current_path.release_buffer();
}

static void swap_segments(fill_segment &a, fill_segment &b)
{
    fill_segment tmp = a;
    a = b;
    b = tmp;
}

void peel_off_and_emit(int i0, int i1, float y0, float y1)
{
    if (y0 == y1)
        return;

    array<fill_segment> slab;
    for (int i = i0; i < i1; ++i) {
        fill_segment *f = &s_current_segments[i];
        float dy = *reinterpret_cast<float *>(&f->m_unk_C) - *reinterpret_cast<float *>(&f->m_unk_4);
        float t = 1.0f;
        if (dy > 0.0f)
            t = (y1 - *reinterpret_cast<float *>(&f->m_unk_4)) / dy;
        float ix = *reinterpret_cast<float *>(&f->m_unk_0) +
                   (*reinterpret_cast<float *>(&f->m_unk_8) - *reinterpret_cast<float *>(&f->m_unk_0)) * t;
        slab.push_back(*f);
        *reinterpret_cast<float *>(&slab.back().m_unk_C) = y1;
        *reinterpret_cast<float *>(&slab.back().m_unk_8) = ix;
        *reinterpret_cast<float *>(&s_current_segments[i].m_unk_4) = y1;
        *reinterpret_cast<float *>(&s_current_segments[i].m_unk_0) = ix;
    }

    qsort(&slab[0], slab.size(), sizeof(slab[0]), compare_segment_x);

    for (int i = 0; i < slab.size() - 1; ++i) {
        fill_segment &s0 = slab[i];
        fill_segment &s1 = slab[i + 1];
        float x1_0 = *reinterpret_cast<float *>(&s0.m_unk_8);
        float x1_1 = *reinterpret_cast<float *>(&s1.m_unk_8);
        if (x1_0 > x1_1) {
            float x0_0 = *reinterpret_cast<float *>(&s0.m_unk_0);
            float x0_1 = *reinterpret_cast<float *>(&s1.m_unk_0);
            if (__builtin_fabsf(x0_0 - x0_1) < __builtin_fabsf(x1_0 - x1_1)) {
                *reinterpret_cast<float *>(&s0.m_unk_0) = x0_1;
                *reinterpret_cast<float *>(&s1.m_unk_0) = x0_0;
                swap_segments(s0, s1);
            } else {
                *reinterpret_cast<float *>(&s0.m_unk_8) = x1_1;
                *reinterpret_cast<float *>(&s1.m_unk_8) = x1_0;
            }
        } else if (*reinterpret_cast<float *>(&s0.m_unk_0) == *reinterpret_cast<float *>(&s1.m_unk_0) &&
                   x1_0 == x1_1 &&
                   s0.m_unk_10 == s1.m_unk_14 &&
                   s0.m_unk_14 == s1.m_unk_10) {
            slab.remove(i + 1);
            slab.remove(i);
            --i;
        }
    }

    if (slab.size() > 0 && slab[0].m_unk_10 == -1 && slab[0].m_unk_14 >= 0) {
        for (int i = 0; i < slab.size() - 1; ++i) {
            if (slab[i].m_unk_14 >= 0) {
                trapezoid tr;
                tr.m_unk_0 = slab[i].m_unk_4;
                tr.m_unk_4 = slab[i].m_unk_C;
                tr.m_unk_8 = slab[i].m_unk_0;
                tr.m_unk_C = slab[i].m_unk_8;
                tr.m_unk_10 = slab[i + 1].m_unk_0;
                tr.m_unk_14 = slab[i + 1].m_unk_8;
                s_accepter->accept_trapezoid(slab[i].m_unk_14, tr);
            }
        }
    } else {
        for (int i = 0; i < slab.size() - 1; ++i) {
            if (slab[i].m_unk_10 >= 0) {
                trapezoid tr;
                tr.m_unk_0 = slab[i].m_unk_4;
                tr.m_unk_4 = slab[i].m_unk_C;
                tr.m_unk_8 = slab[i].m_unk_0;
                tr.m_unk_C = slab[i].m_unk_8;
                tr.m_unk_10 = slab[i + 1].m_unk_0;
                tr.m_unk_14 = slab[i + 1].m_unk_8;
                s_accepter->accept_trapezoid(slab[i].m_unk_10, tr);
            }
        }
    }
}

} // namespace tesselate

triangle_intersector::triangle_intersector()
    : m_tesselator_accepter(new (static_cast<swf::MemHint>(0)) tesselator_accepter(true, false, true))
{
}

} // namespace gameswf
