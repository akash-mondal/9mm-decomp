// Based on public-domain gameswf (tu-testbed): gameswf_tesselate.cpp
#include "gameswf/array.h"
#include "gameswf/point.h"
#include "gameswf/tesselate/fill_segment.h"
#include "gameswf/tesselate/trapezoid.h"
#include "gameswf/tesselate/trapezoid_accepter.h"
#include "gameswf/tesselate_new/mesh_accepter.h"
#include "functions.h"
#include <cmath>
#include <cstdlib>

namespace gameswf {

namespace tesselate {

static inline float &seg_x0(fill_segment &s) { return *reinterpret_cast<float *>(&s.m_unk_0); }
static inline float &seg_y0(fill_segment &s) { return *reinterpret_cast<float *>(&s.m_unk_4); }
static inline float &seg_x1(fill_segment &s) { return *reinterpret_cast<float *>(&s.m_unk_8); }
static inline float &seg_y1(fill_segment &s) { return *reinterpret_cast<float *>(&s.m_unk_C); }
static inline float seg_x0(const fill_segment &s) { return *reinterpret_cast<const float *>(&s.m_unk_0); }
static inline float seg_y0(const fill_segment &s) { return *reinterpret_cast<const float *>(&s.m_unk_4); }
static inline float seg_x1(const fill_segment &s) { return *reinterpret_cast<const float *>(&s.m_unk_8); }
static inline float seg_y1(const fill_segment &s) { return *reinterpret_cast<const float *>(&s.m_unk_C); }

static inline fill_segment make_fill_segment(const point &a, const point &b, int left_style, int right_style, int line_style)
{
    fill_segment s;
    seg_x0(s) = a.m_unk_0;
    seg_y0(s) = a.m_unk_4;
    seg_x1(s) = b.m_unk_0;
    seg_y1(s) = b.m_unk_4;
    s.m_unk_10 = left_style;
    s.m_unk_14 = right_style;
    s.m_unk_18 = line_style;
    if (seg_y0(s) > seg_y1(s)) {
        float tx = seg_x0(s), ty = seg_y0(s);
        seg_x0(s) = seg_x1(s);
        seg_y0(s) = seg_y1(s);
        seg_x1(s) = tx;
        seg_y1(s) = ty;
        int st = s.m_unk_10;
        s.m_unk_10 = s.m_unk_14;
        s.m_unk_14 = st;
    }
    return s;
}

static float s_tolerance = 1.0f;
static trapezoid_accepter *s_accepter = 0;
static array<fill_segment> s_current_segments;
static array<point> s_current_path;
static point s_last_point;
static int s_current_left_style;
static int s_current_right_style;
static int s_current_line_style;
static bool s_shape_has_line;
static bool s_shape_has_fill;

int compare_segment_y(const void *lhs, const void *rhs)
{
    const fill_segment *sa = static_cast<const fill_segment *>(lhs);
    const fill_segment *sb = static_cast<const fill_segment *>(rhs);
    const float ay0 = seg_y0(*sa);
    const float by0 = seg_y0(*sb);
    if (ay0 < by0) {
        return -1;
    } else if (ay0 == by0) {
        const float ah = seg_y1(*sa) - seg_y0(*sa);
        const float bh = seg_y1(*sb) - seg_y0(*sb);
        if (ah < bh) return -1;
        if (ah == bh) return 0;
        return 1;
    } else {
        return 1;
    }
}

static int compare_segment_x_local(const void *lhs, const void *rhs)
{
    const fill_segment *sa = static_cast<const fill_segment *>(lhs);
    const fill_segment *sb = static_cast<const fill_segment *>(rhs);
    float xa = seg_x0(*sa);
    float xb = seg_x0(*sb);
    if (xa < xb) return -1;
    if (xa > xb) return 1;
    return 0;
}

void peel_off_and_emit(int i0, int i1, float y0, float y1)
{
    if (y0 == y1) return;
    array<fill_segment> slab;
    for (int i = i0; i < i1; ++i) {
        fill_segment *f = &s_current_segments[i];
        float dy = seg_y1(*f) - seg_y0(*f);
        float t = 1.0f;
        if (dy > 0.0f) {
            t = (y1 - seg_y0(*f)) / dy;
        }
        float ix = seg_x0(*f) + (seg_x1(*f) - seg_x0(*f)) * t;
        slab.push_back(*f);
        seg_y1(slab.back()) = y1;
        seg_x1(slab.back()) = ix;
        seg_y0(s_current_segments[i]) = y1;
        seg_x0(s_current_segments[i]) = ix;
    }
    std::qsort(&slab[0], slab.size(), sizeof(slab[0]), compare_segment_x_local);
    for (int i = 0; i < slab.size() - 1; ++i) {
        fill_segment &s0 = slab[i];
        fill_segment &s1 = slab[i + 1];
        float x1_0 = seg_x1(s0);
        float x1_1 = seg_x1(s1);
        if (x1_0 > x1_1) {
            float x0_0 = seg_x0(s0);
            float x0_1 = seg_x0(s1);
            if (std::fabs(x0_0 - x0_1) < std::fabs(x1_0 - x1_1)) {
                seg_x0(s0) = x0_1;
                seg_x0(s1) = x0_0;
                fill_segment tmp = s0;
                s0 = s1;
                s1 = tmp;
            } else {
                seg_x1(s0) = x1_1;
                seg_x1(s1) = x1_0;
            }
        } else if (seg_x0(s0) == seg_x0(s1) && x1_0 == x1_1 && s0.m_unk_10 == s1.m_unk_14 && s0.m_unk_14 == s1.m_unk_10) {
            slab.remove(i + 1);
            slab.remove(i);
            --i;
        }
    }
    if (slab.size() > 0 && slab[0].m_unk_10 == -1 && slab[0].m_unk_14 >= 0) {
        for (int i = 0; i < slab.size() - 1; ++i) {
            if (slab[i].m_unk_14 >= 0) {
                trapezoid tr;
                *reinterpret_cast<float *>(&tr.m_unk_0) = seg_y0(slab[i]);
                *reinterpret_cast<float *>(&tr.m_unk_4) = seg_y1(slab[i]);
                *reinterpret_cast<float *>(&tr.m_unk_8) = seg_x0(slab[i]);
                *reinterpret_cast<float *>(&tr.m_unk_C) = seg_x1(slab[i]);
                *reinterpret_cast<float *>(&tr.m_unk_10) = seg_x0(slab[i + 1]);
                *reinterpret_cast<float *>(&tr.m_unk_14) = seg_x1(slab[i + 1]);
                s_accepter->accept_trapezoid(slab[i].m_unk_14, tr);
            }
        }
    } else {
        for (int i = 0; i < slab.size() - 1; ++i) {
            if (slab[i].m_unk_10 >= 0) {
                trapezoid tr;
                *reinterpret_cast<float *>(&tr.m_unk_0) = seg_y0(slab[i]);
                *reinterpret_cast<float *>(&tr.m_unk_4) = seg_y1(slab[i]);
                *reinterpret_cast<float *>(&tr.m_unk_8) = seg_x0(slab[i]);
                *reinterpret_cast<float *>(&tr.m_unk_C) = seg_x1(slab[i]);
                *reinterpret_cast<float *>(&tr.m_unk_10) = seg_x0(slab[i + 1]);
                *reinterpret_cast<float *>(&tr.m_unk_14) = seg_x1(slab[i + 1]);
                s_accepter->accept_trapezoid(slab[i].m_unk_10, tr);
            }
        }
    }
}

void begin_shape(trapezoid_accepter *accepter, float curve_error_tolerance)
{
    s_accepter = accepter;
    s_current_segments.resize(0);
    s_current_path.resize(0);
    if (curve_error_tolerance > 0.0f) {
        s_tolerance = curve_error_tolerance;
    } else {
        s_tolerance = 1.0f;
    }
    s_current_line_style = -1;
    s_current_left_style = -1;
    s_current_right_style = -1;
    s_shape_has_fill = false;
    s_shape_has_line = false;
}

void output_current_segments()
{
    if (s_shape_has_fill && s_current_segments.size() > 0) {
        std::qsort(&s_current_segments[0], s_current_segments.size(), sizeof(s_current_segments[0]), compare_segment_y);
        int base = 0;
        while (base < s_current_segments.size()) {
            float ytop = seg_y0(s_current_segments[base]);
            int next_base = base + 1;
            for (;;) {
                if (next_base == s_current_segments.size() || seg_y0(s_current_segments[next_base]) > ytop) {
                    break;
                }
                next_base++;
            }
            std::qsort(&s_current_segments[base], next_base - base, sizeof(s_current_segments[0]), compare_segment_y);
            if (s_current_segments.size() <= next_base || seg_y1(s_current_segments[base]) <= seg_y0(s_current_segments[next_base])) {
                float ybottom = seg_y1(s_current_segments[base]);
                peel_off_and_emit(base, next_base, ytop, ybottom);
                while (base < s_current_segments.size() && seg_y1(s_current_segments[base]) <= ybottom) {
                    base++;
                }
            } else {
                float ybottom = seg_y0(s_current_segments[next_base]);
                peel_off_and_emit(base, next_base, ytop, ybottom);
            }
        }
    }
    s_current_segments.clear();
    s_current_segments.release_buffer();
}

void begin_path(int style_left, int style_right, int line_style, float px, float py)
{
    s_current_left_style = style_left;
    s_current_right_style = style_right;
    s_current_line_style = line_style;
    s_last_point.m_unk_0 = px;
    s_last_point.m_unk_4 = py;
    s_current_path.resize(0);
    s_current_path.push_back(s_last_point);
    if (style_left != -1 || style_right != -1) {
        s_shape_has_fill = true;
    }
    if (line_style != -1) {
        s_shape_has_line = true;
    }
}

void add_line_segment(float px, float py)
{
    point p(px, py);
    s_current_segments.push_back(make_fill_segment(s_last_point, p, s_current_left_style, s_current_right_style, s_current_line_style));
    s_last_point = p;
    s_current_path.push_back(p);
}

void curve(float p0x, float p0y, float p1x, float p1y, float p2x, float p2y)
{
    float midx = (p0x + p2x) * 0.5f;
    float midy = (p0y + p2y) * 0.5f;
    float qx = (midx + p1x) * 0.5f;
    float qy = (midy + p1y) * 0.5f;
    float dist = std::fabs(midx - qx) + std::fabs(midy - qy);
    if (dist < s_tolerance) {
        add_line_segment(p2x, p2y);
    } else {
        curve(p0x, p0y, (p0x + p1x) * 0.5f, (p0y + p1y) * 0.5f, qx, qy);
        curve(qx, qy, (p1x + p2x) * 0.5f, (p1y + p2y) * 0.5f, p2x, p2y);
    }
}

void add_curve_segment(float ctrlx, float ctrly, float px, float py)
{
    if (ctrlx == px && ctrly == py) {
        add_line_segment(px, py);
    } else {
        curve(s_last_point.m_unk_0, s_last_point.m_unk_4, ctrlx, ctrly, px, py);
    }
}

void end_path()
{
    if (s_current_line_style >= 0 && s_current_path.size() > 1) {
        s_accepter->accept_line_strip(s_current_line_style, &s_current_path[0], s_current_path.size());
    }
    s_current_path.resize(0);
}

} // namespace tesselate

namespace tesselate_new {

struct path_part {
    path_part()
        : m_left_style(-1)
        , m_right_style(-1)
        , m_line_style(-1)
        , m_closed(false)
        , m_processed(false)
    {
    }

    int m_left_style;
    int m_right_style;
    int m_line_style;
    bool m_closed;
    bool m_processed;
    array<point> m_verts;
};

static float s_tolerance = 1.0f;
static mesh_accepter *s_accepter = 0;
static array<path_part> s_path_parts;
static point s_last_point;

void begin_shape(mesh_accepter *accepter, float curve_error_tolerance)
{
    s_accepter = accepter;
    if (curve_error_tolerance > 0.0f) {
        s_tolerance = curve_error_tolerance;
    } else {
        s_tolerance = 1.0f;
    }
}

static inline bool points_equal(const point &lhs, const point &rhs)
{
    return lhs.m_unk_0 == rhs.m_unk_0 && lhs.m_unk_4 == rhs.m_unk_4;
}

bool try_to_combine_path(int index)
{
    path_part *pp = &s_path_parts[index];
    if (pp->m_closed || pp->m_right_style == -1 || pp->m_verts.size() <= 0) {
        return false;
    }
    if (points_equal(pp->m_verts[0], pp->m_verts.back())) {
        pp->m_closed = true;
        return true;
    }
    int style = pp->m_right_style;
    for (int i = 0; i < s_path_parts.size(); i++) {
        if (i == index) continue;
        path_part *po = &s_path_parts[i];
        if (!po->m_closed && po->m_right_style == style && po->m_verts.size() > 0) {
            if (points_equal(po->m_verts[0], pp->m_verts.back())) {
                for (int j = 1; j < po->m_verts.size(); j++) {
                    pp->m_verts.push_back(po->m_verts[j]);
                }
                po->m_right_style = -1;
                return true;
            } else if (points_equal(po->m_verts.back(), pp->m_verts[0])) {
                for (int j = 1; j < pp->m_verts.size(); j++) {
                    po->m_verts.push_back(pp->m_verts[j]);
                }
                pp->m_right_style = -1;
                return true;
            }
        }
    }
    return false;
}

void copy_points_into_array(array<float> *out, const array<point> &in)
{
    if (in.size() > 0) {
        out->resize((in.size() - 1) * 2);
        for (int i = 0; i < in.size() - 1; i++) {
            (*out)[i * 2] = in[i].m_unk_0;
            (*out)[i * 2 + 1] = in[i].m_unk_4;
        }
    }
}

void end_shape()
{
    for (int i = 0, n = s_path_parts.size(); i < n; i++) {
        int lstyle = s_path_parts[i].m_left_style;
        int rstyle = s_path_parts[i].m_right_style;
        if (lstyle >= 0) {
            if (rstyle == -1) {
                s_path_parts[i].m_right_style = lstyle;
                s_path_parts[i].m_left_style = -1;
                int sz = s_path_parts[i].m_verts.size();
                for (int j = 0, k = sz >> 1; j < k; j++) {
                    point tmp = s_path_parts[i].m_verts[j];
                    s_path_parts[i].m_verts[j] = s_path_parts[i].m_verts[sz - j - 1];
                    s_path_parts[i].m_verts[sz - j - 1] = tmp;
                }
            } else {
                s_path_parts.resize(s_path_parts.size() + 1);
                path_part *pold = &s_path_parts[i];
                path_part *pnew = &s_path_parts.back();
                pnew->m_right_style = lstyle;
                pnew->m_verts.reserve(pold->m_verts.size());
                for (int k = pold->m_verts.size() - 1; k >= 0; k--) {
                    pnew->m_verts.push_back(pold->m_verts[k]);
                }
                pold->m_left_style = -1;
            }
        }
    }

    for (;;) {
        bool did_work = false;
        for (int i = 0; i < s_path_parts.size(); i++) {
            did_work = did_work || try_to_combine_path(i);
        }
        if (!did_work) break;
    }

    for (int i = 0; i < s_path_parts.size(); i++) {
        path_part *pp = &s_path_parts[i];
        if (!pp->m_processed && pp->m_right_style != -1 && pp->m_closed && pp->m_verts.size() > 0) {
            pp->m_processed = true;
            int style = pp->m_right_style;
            array<array<float> > paths;
            paths.resize(paths.size() + 1);
            copy_points_into_array(&paths.back(), pp->m_verts);
            for (int j = i + 1; j < s_path_parts.size(); j++) {
                path_part *pj = &s_path_parts[j];
                if (!pj->m_processed && pj->m_right_style == style && pj->m_closed && pj->m_verts.size() > 0) {
                    paths.resize(paths.size() + 1);
                    copy_points_into_array(&paths.back(), pj->m_verts);
                    pj->m_processed = true;
                }
            }
            array<float> trilist;
            ear_clip_triangulate::compute(&trilist, paths.size(), &paths[0], -1, 0);
            if (trilist.size() > 0) {
                s_accepter->begin_trilist(style, trilist.size() / 6);
                s_accepter->accept_trilist_batch(reinterpret_cast<point *>(&trilist[0]), trilist.size() / 2);
                s_accepter->end_trilist();
            }
        }
    }

    s_accepter->end_shape();
    s_accepter = 0;
    s_path_parts.resize(0);
}

void begin_path(int style_left, int style_right, int line_style, float px, float py)
{
    s_path_parts.resize(s_path_parts.size() + 1);
    s_path_parts.back().m_left_style = style_left;
    s_path_parts.back().m_right_style = style_right;
    s_path_parts.back().m_line_style = line_style;
    s_last_point.m_unk_0 = px;
    s_last_point.m_unk_4 = py;
    s_path_parts.back().m_verts.push_back(s_last_point);
}

void add_line_segment(float px, float py)
{
    s_last_point.m_unk_0 = px;
    s_last_point.m_unk_4 = py;
    s_path_parts.back().m_verts.push_back(s_last_point);
}

void curve(float p0x, float p0y, float p1x, float p1y, float p2x, float p2y)
{
    float midx = (p0x + p2x) * 0.5f;
    float midy = (p0y + p2y) * 0.5f;
    float qx = (midx + p1x) * 0.5f;
    float qy = (midy + p1y) * 0.5f;
    float dist = std::fabs(midx - qx) + std::fabs(midy - qy);
    if (dist < s_tolerance) {
        add_line_segment(p2x, p2y);
    } else {
        curve(p0x, p0y, (p0x + p1x) * 0.5f, (p0y + p1y) * 0.5f, qx, qy);
        curve(qx, qy, (p1x + p2x) * 0.5f, (p1y + p2y) * 0.5f, p2x, p2y);
    }
}

void add_curve_segment(float ctrlx, float ctrly, float px, float py)
{
    if (ctrlx == px && ctrly == py) {
        add_line_segment(px, py);
    } else {
        curve(s_last_point.m_unk_0, s_last_point.m_unk_4, ctrlx, ctrly, px, py);
    }
}

void end_path()
{
    if (s_path_parts.back().m_line_style >= 0 && s_path_parts.back().m_verts.size() > 1) {
        s_accepter->accept_line_strip(s_path_parts.back().m_line_style, &s_path_parts.back().m_verts[0], s_path_parts.back().m_verts.size());
    }
}

} // namespace tesselate_new

} // namespace gameswf
