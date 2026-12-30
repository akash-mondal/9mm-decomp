#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/index_box.h"

namespace gameswf {
// size not seen, from gameswf::ear_clip_wrapper<float, gameswf::ear_clip_triangulate::ear_clip_array_io<float>, gameswf::ear_clip_triangulate::ear_clip_array_io<float> >
template<typename T0, typename T1, typename T2> struct ear_clip_wrapper {
    struct edge;
    struct path_info;
    struct poly_vert;
    struct tristate;
    struct vert_index_sorter;
    // size about 0x8 (never allocated alone), from gameswf::ear_clip_wrapper<float, gameswf::ear_clip_triangulate::ear_clip_array_io<float>, gameswf::ear_clip_triangulate::ear_clip_array_io<float> >::e
    struct edge {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
    };
    // size about 0xC (never allocated alone), from gameswf::ear_clip_wrapper<float, gameswf::ear_clip_triangulate::ear_clip_array_io<float>, gameswf::ear_clip_triangulate::ear_clip_array_io<float> >::p
    struct path_info {
        bool operator<(const path_info &other) const { return m_unk_8 < other.m_unk_8; }

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    // size about 0x14 (never allocated alone), from gameswf::ear_clip_wrapper<float, gameswf::ear_clip_triangulate::ear_clip_array_io<float>, gameswf::ear_clip_triangulate::ear_clip_array_io<float> >::p
    struct poly_vert {

        gameswf::vec2<T0> m_unk_0; // +0x0
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        int m_unk_10; // +0x10
    };
    // size about 0x48 (never allocated alone), from gameswf::ear_clip_wrapper<float, gameswf::ear_clip_triangulate::ear_clip_array_io<float>, gameswf::ear_clip_triangulate::ear_clip_array_io<float> >::t
    struct tristate {
        ~tristate();

        T1 *m_unk_0; // +0x0
        gameswf::array<typename gameswf::ear_clip_wrapper<T0, T1, T1>::poly_vert> m_unk_4; // +0x4
        gameswf::array<typename gameswf::ear_clip_wrapper<T0, T1, T1>::path_info> m_unk_14; // +0x14
        int m_unk_24; // +0x24
        gameswf::index_box<T0> m_unk_28; // +0x28
        T0 m_unk_38; // +0x38
        gameswf::grid_index_point<T0, bool> *m_unk_3C; // +0x3C
        int m_unk_40; // +0x40
        gameswf::array<T0> *m_unk_44; // +0x44
    };
    // sort by x, then by y
    static int compare_vertices(const poly_vert &a, const poly_vert &b)
    {
        if (a.m_unk_0.m_unk_0 < b.m_unk_0.m_unk_0)
            return -1;
        else if (a.m_unk_0.m_unk_0 > b.m_unk_0.m_unk_0)
            return 1;
        else {
            if (a.m_unk_0.m_unk_4 < b.m_unk_0.m_unk_4)
                return -1;
            else if (a.m_unk_0.m_unk_4 > b.m_unk_0.m_unk_4)
                return 1;
        }
        return 0;
    }
    struct vert_index_sorter {
        vert_index_sorter(const gameswf::array<poly_vert> &verts) : m_verts(verts) {}
        bool operator()(int a, int b) { return compare_vertices(m_verts[a], m_verts[b]) == -1; }

        const gameswf::array<poly_vert> &m_verts;
    };
    HEADER_INLINE static bool vertex_in_cone(const gameswf::vec2<T0> &, const gameswf::vec2<T0> &, const gameswf::vec2<T0> &, const gameswf::vec2<T0> &); // 0x3e1a15
    HEADER_INLINE static int debug_centroid(const typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *, int, int, int); // 0x3e1b49
    HEADER_INLINE static void add_edge(gameswf::grid_index_box<T0, bool> *, const gameswf::vec2<T0> &, const gameswf::vec2<T0> &); // 0x3e2ab8
    HEADER_INLINE static void add_all_edges_into_index(typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *, gameswf::grid_index_box<T0, bool> *); // 0x3e2b6a
    HEADER_INLINE static void debug_make_plus(gameswf::array<T0> *, const gameswf::vec2<T0> &); // 0x3e2bf8
    HEADER_INLINE static void debug_make_x(gameswf::array<T0> *, const gameswf::vec2<T0> &); // 0x3e2cd5
    HEADER_INLINE static void debug_make_square(gameswf::array<T0> *, const gameswf::vec2<T0> &); // 0x3e2df6
    HEADER_INLINE static void fill_debug_out(typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *); // 0x3e301b
    HEADER_INLINE static void sort_and_remap(typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *); // 0x3e38b9
    HEADER_INLINE static bool any_edge_intersects(const typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *, const typename gameswf::ear_clip_wrapper<T0, T1, T1>::edge &, gameswf::grid_index_box<T0, bool> *); // 0x3e3c39
    HEADER_INLINE static void join_paths_into_one_poly(typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *); // 0x3e3d8a
    HEADER_INLINE static void init(typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *, T1 *, T1 *, int, gameswf::array<T0> *); // 0x3e3f9c
    HEADER_INLINE static bool any_reflex_vert_in_triangle(const typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *, int, int, int); // 0x3e4402
    HEADER_INLINE static T0 find_ear_vertex(const typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *, int, int); // 0x3e4823
    HEADER_INLINE static bool find_and_clip_ear(typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *); // 0x3e4d08
    HEADER_INLINE static void triangulate_plane(typename gameswf::ear_clip_wrapper<T0, T1, T1>::tristate *); // 0x3e4ea7
    HEADER_INLINE void compute_triangulation_impl(T1 *, T1 *, int, gameswf::array<T0> *); // 0x3e4efc
};
}
