#include "gameswf/path.h"
#include "gameswf/edge.h"
#include "functions.h"
#include "globals.h"

void gameswf::path::tesselate_new() const
{
    int i;
    gameswf::tesselate_new::begin_path(m_unk_0 - 1, m_unk_4 - 1, m_unk_8 - 1, m_unk_C, m_unk_10);
    for (i = 0; i < m_unk_14.m_unk_4; i = i + 1) {
        gameswf::edge *a_edge = reinterpret_cast<gameswf::edge *>(i * 0x10 + reinterpret_cast<int>(m_unk_14.m_unk_0));
        gameswf::tesselate_new::add_curve_segment(a_edge->m_unk_0, a_edge->m_unk_4, a_edge->m_unk_8, a_edge->m_unk_C);
    }
    gameswf::tesselate_new::end_path();
}

void gameswf::path::tesselate() const
{
    int i;
    gameswf::tesselate::begin_path(m_unk_0 - 1, m_unk_4 - 1, m_unk_8 - 1, m_unk_C, m_unk_10);
    for (i = 0; i < m_unk_14.m_unk_4; i = i + 1) {
        gameswf::edge *a_edge = reinterpret_cast<gameswf::edge *>(i * 0x10 + reinterpret_cast<int>(m_unk_14.m_unk_0));
        gameswf::tesselate::add_curve_segment(a_edge->m_unk_0, a_edge->m_unk_4, a_edge->m_unk_8, a_edge->m_unk_C);
    }
    gameswf::tesselate::end_path();
}
