// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CMeshConnectivity.h"
#include "glitch/core/vector3d.h"
#include "glitch/os/Printer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/SVertexStream.h"
#include <algorithm>
#include <iostream>
#include <vector>

namespace glitch { namespace scene {

namespace {

// A vertex position with the first index that had it.
struct SWeldedVertex {
    SWeldedVertex(unsigned short index, const core::vector3df &position) : m_index(index), m_position(position) {}

    unsigned short m_index;
    core::vector3df m_position;
};

struct SamePosition {
    explicit SamePosition(const core::vector3df &position) : m_x(position.X), m_y(position.Y), m_z(position.Z) {}
    bool operator()(const SWeldedVertex &vertex) const
    {
        return m_x == vertex.m_position.X && m_y == vertex.m_position.Y && m_z == vertex.m_position.Z;
    }

    float m_x;
    float m_y;
    float m_z;
};

typedef std::vector<SWeldedVertex, core::SAllocator<SWeldedVertex> > WeldedVertices;

}

inline void CMeshConnectivity::SEdge::addFace(unsigned int face)
{
    if (m_unk_C == 2) {
        os::Printer::log("Edge Warning : An edge have more than 2 faces, it might gives unexpected results.", ELOGL_3);
        return;
    }
    m_unk_4[m_unk_C++] = face;
}

inline void CMeshConnectivity::addEdgeWithFace(SEdge &edge, unsigned int face)
{
    std::vector<SEdge, core::SAllocator<SEdge> >::iterator known = std::find(m_unk_4.begin(), m_unk_4.end(), edge);
    if (known == m_unk_4.end()) {
        edge.addFace(face);
        m_unk_4.push_back(edge);
    } else {
        known->addFace(face);
    }
}

void CMeshConnectivity::creatEdgeList(bool weldVertices)
{
    const video::CPrimitiveStream::SMapBuffer<const unsigned short> indices(m_meshBuffer->m_primitiveStream, video::EBRMA_1);
    const video::SVertexStream::SMapBuffer<const core::vector3df> positions(boost::intrusive_ptr<const video::CVertexStreams>(m_meshBuffer->m_unk_8)->getStreams()[0], video::EBRMA_1);

    const unsigned int indexCount = m_meshBuffer->m_primitiveStream.m_unk_8;
    unsigned short *const vertices = new unsigned short[indexCount];
    delete[] m_unk_10;
    const unsigned int triangleCount = indexCount / 3;
    m_unk_10 = new STriangle[triangleCount];

    if (weldVertices) {
        WeldedVertices welded;
        for (unsigned int i = 0; i != indexCount; ++i) {
            unsigned short index = indices.m_unk_4[i];
            const core::vector3df &position = positions[index];
            const WeldedVertices::iterator known = std::find_if(welded.begin(), welded.end(), SamePosition(position));
            if (known != welded.end())
                index = known->m_index;
            else
                welded.push_back(SWeldedVertex(index, position));
            vertices[i] = index;
        }
    } else {
        for (unsigned int i = 0; i != indexCount; ++i)
            vertices[i] = indices.m_unk_4[i];
    }

    m_unk_14 = triangleCount;
    for (unsigned int i = 0; i < m_unk_14; ++i) {
        const unsigned short a = vertices[i * 3];
        const unsigned short b = vertices[i * 3 + 1];
        const unsigned short c = vertices[i * 3 + 2];
        STriangle &triangle = m_unk_10[i];
        triangle.m_unk_0[2] = c;
        triangle.m_unk_0[1] = b;
        triangle.m_unk_0[0] = a;

        SEdge first(a, b);
        addEdgeWithFace(first, i);
        SEdge second(b, c);
        addEdgeWithFace(second, i);
        SEdge third(c, a);
        addEdgeWithFace(third, i);
    }
    delete[] vertices;
}

CMeshConnectivity::CMeshConnectivity(const boost::intrusive_ptr<const CMeshBuffer> &meshBuffer)
    : m_meshBuffer(meshBuffer), m_unk_10(0), m_unk_14(0)
{
}

CMeshConnectivity::~CMeshConnectivity()
{
    delete[] m_unk_10;
}

}}
