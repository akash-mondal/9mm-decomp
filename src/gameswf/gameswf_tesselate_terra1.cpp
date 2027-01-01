// Based on public-domain gameswf (tu-testbed): gameswf_tesselate.cpp
#include "gameswf/array.h"
#include "gameswf/point.h"
#include "gameswf/tesselate/fill_segment.h"
#include "gameswf/tesselate/trapezoid.h"
#include "gameswf/tesselate/trapezoid_accepter.h"
#include "gameswf/tesselate_new/mesh_accepter.h"
#include <cmath>
#include <cstdlib>

namespace gameswf {

namespace ear_clip_triangulate {
void compute(array<float> *, int, const array<float> *, int, array<float> *);
}

namespace tesselate {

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

static int compare_segment_y(const void *a, const void *b)
{
    const fill_segment *lhs = static_cast<const fill_segment *>(a);
    const fill_segment *rhs = static_cast<const fill_segment *>(b);
    const float ay0 = lhs->m_begin.m_unk_4;
    const float by0 = rhs->m_begin.m_unk_4;
    if (ay0 < by0) {
        return -1;
    } else if (ay0 == by0) {
        const float ah = lhs->get_height();
        const float bh = rhs->get_height();
        if (ah < bh) {
            return -1;
        } else if (ah == bh) {
            return 0;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}

static int compare_segment_x(const void *a, const void *b)
{
    const fill_segment *lhs = static_cast<const fill_segment *>(a);
    const fill_segment *rhs = static_cast<const fill_segment *>(b);
    const float ax0 = lhs->m_begin.m_unk_0;
    const float bx0 = rhs->m_begin.m_unk_0;
    if (ax0 < bx0) {
        return -1;
    } else if (ax0 == bx0) {
        const float ax1 = lhs->m_end.m_unk_0;
        const float bx1 = rhs->m_end.m_unk_0;
        if (ax1 < bx1) {
            return -1;
        } else if (ax1 == bx1) {
            return 0;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}

static void peel_off_and_emit(int i0, int i1, float y0, float y1)
{
    if (y0 == y1) return;
    array<fill_segment> slab;
    for (int i = i0; i < i1; ++i) {
        fill_segment *f = &s_current_segments[i];
        float dy = f->m_end.m_unk_4 - f->m_begin.m_unk_4;
        float t = 1.0f;
        if (dy > 0.0f) {
            t = (y1 - f->m_begin.m_unk_4) / dy;
        }
        point intersection;
        intersection.m_unk_4 = y1;
        intersection.m_unk_0 = f->m_begin.m_unk_0 + (f->m_end.m_unk_0 - f->m_begin.m_unk_0) * t;

        slab.push_back(*f);
        slab.back().m_end = intersection;
        s_current_segments[i].m_begin = intersection;
    }
    std::qsort(&slab[0], slab.size(), sizeof(slab[0]), compare_segment_x);
    for (int i = 0; i < slab.size() - 1; ++i) {
        fill_segment &left = slab[i];
        fill_segment &right = slab[i + 1];
        if (left.m_end.m_unk_0 > right.m_end.m_unk_0) {
            // the two segments cross inside of the slab
            if (std::fabs(left.m_begin.m_unk_0 - right.m_begin.m_unk_0) < std::fabs(left.m_end.m_unk_0 - right.m_end.m_unk_0)) {
                swap(&left.m_begin.m_unk_0, &right.m_begin.m_unk_0);
                swap(&slab[i], &slab[i + 1]);
            } else {
                swap(&left.m_end.m_unk_0, &right.m_end.m_unk_0);
            }
        } else if (left.m_begin.m_unk_0 == right.m_begin.m_unk_0 && left.m_end.m_unk_0 == right.m_end.m_unk_0
            && left.m_left_style == right.m_right_style && left.m_right_style == right.m_left_style) {
            slab.remove(i + 1);
            slab.remove(i);
            --i;
        }
    }
    if (slab.size() > 0 && slab[0].m_left_style == -1 && slab[0].m_right_style >= 0) {
        for (int i = 0; i < slab.size() - 1; ++i) {
            if (slab[i].m_right_style >= 0) {
                trapezoid tr;
                tr.m_y0 = slab[i].m_begin.m_unk_4;
                tr.m_y1 = slab[i].m_end.m_unk_4;
                tr.m_lx0 = slab[i].m_begin.m_unk_0;
                tr.m_lx1 = slab[i].m_end.m_unk_0;
                tr.m_rx0 = slab[i + 1].m_begin.m_unk_0;
                tr.m_rx1 = slab[i + 1].m_end.m_unk_0;
                s_accepter->accept_trapezoid(slab[i].m_right_style, tr);
            }
        }
    } else {
        for (int i = 0; i < slab.size() - 1; ++i) {
            if (slab[i].m_left_style >= 0) {
                trapezoid tr;
                tr.m_y0 = slab[i].m_begin.m_unk_4;
                tr.m_y1 = slab[i].m_end.m_unk_4;
                tr.m_lx0 = slab[i].m_begin.m_unk_0;
                tr.m_lx1 = slab[i].m_end.m_unk_0;
                tr.m_rx0 = slab[i + 1].m_begin.m_unk_0;
                tr.m_rx1 = slab[i + 1].m_end.m_unk_0;
                s_accepter->accept_trapezoid(slab[i].m_left_style, tr);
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
            float ytop = s_current_segments[base].m_begin.m_unk_4;
            int next_base = base + 1;
            for (;;) {
                if (next_base == s_current_segments.size() || s_current_segments[next_base].m_begin.m_unk_4 > ytop) {
                    break;
                }
                next_base++;
            }
            std::qsort(&s_current_segments[base], next_base - base, sizeof(s_current_segments[0]), compare_segment_y);
            if (s_current_segments.size() <= next_base || s_current_segments[base].m_end.m_unk_4 <= s_current_segments[next_base].m_begin.m_unk_4) {
                float ybottom = s_current_segments[base].m_end.m_unk_4;
                peel_off_and_emit(base, next_base, ytop, ybottom);
                while (base < s_current_segments.size() && s_current_segments[base].m_end.m_unk_4 <= ybottom) {
                    base++;
                }
            } else {
                float ybottom = s_current_segments[next_base].m_begin.m_unk_4;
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
    s_current_segments.push_back(fill_segment(s_last_point, p, s_current_left_style, s_current_right_style, s_current_line_style));
    s_last_point = p;
    s_current_path.push_back(p);
}

static void curve(float p0x, float p0y, float p1x, float p1y, float p2x, float p2y)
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

void end_shape()
{
    output_current_segments();
    s_accepter = NULL;
    s_current_path.clear();
    s_current_path.release_buffer();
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
                s_path_parts[i].m_right_style = s_path_parts[i].m_left_style;
                s_path_parts[i].m_left_style = -1;
                int sz = s_path_parts[i].m_verts.size();
                for (int j = 0, k = sz >> 1; j < k; j++) {
                    swap(&s_path_parts[i].m_verts[j], &s_path_parts[i].m_verts[sz - j - 1]);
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

static void curve(float p0x, float p0y, float p1x, float p1y, float p2x, float p2y)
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
