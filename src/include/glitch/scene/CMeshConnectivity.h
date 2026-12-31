#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"

namespace glitch { namespace scene {
// size 0x18
struct CMeshConnectivity {
    struct SEdge;
    // size about 0x10 (never allocated alone)
    struct SEdge {
        SEdge(unsigned short a, unsigned short b)
        {
            m_unk_C = 0;
            m_vertices[0] = glitch::core::min_(a, b);
            m_vertices[1] = std::max(a, b);
        }
        void addFace(unsigned int);
        bool operator==(const SEdge &other) const { return m_unk_0 == other.m_unk_0; }

        union {
            unsigned short m_vertices[2]; // +0x0, the lower one first
            unsigned int m_unk_0; // +0x0, both together
        };
        int m_unk_4[2]; // +0x4
        unsigned short m_unk_C; // +0xC
    };
    // size 6
    struct STriangle {
        // the default is no vertex
        STriangle()
        {
            m_unk_0[0] = 0xffff;
            m_unk_0[1] = 0xffff;
            m_unk_0[2] = 0xffff;
        }

        unsigned short m_unk_0[3]; // +0x0, the vertices
    };
    ~CMeshConnectivity(); // 0x3a4ace
    CMeshConnectivity(const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &); // 0x3a4b16
    void creatEdgeList(bool); // 0x3a4b50
    HEADER_INLINE void addEdgeWithFace(glitch::scene::CMeshConnectivity::SEdge &, unsigned int); // 0x3a5406

    boost::intrusive_ptr<const glitch::scene::CMeshBuffer> m_meshBuffer; // +0x0
    std::vector<glitch::scene::CMeshConnectivity::SEdge, glitch::core::SAllocator<glitch::scene::CMeshConnectivity::SEdge> > m_unk_4; // +0x4
    glitch::scene::CMeshConnectivity::STriangle *m_unk_10; // +0x10
    unsigned long m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::scene::CMeshConnectivity, 0x18);
AT(glitch::scene::CMeshConnectivity, m_meshBuffer, 0x0);
AT(glitch::scene::CMeshConnectivity, m_unk_14, 0x14);
SIZE_IS(glitch::scene::CMeshConnectivity::SEdge, 0x10); // estimated
AT(glitch::scene::CMeshConnectivity::SEdge, m_vertices, 0x0);
AT(glitch::scene::CMeshConnectivity::SEdge, m_unk_C, 0xC);
