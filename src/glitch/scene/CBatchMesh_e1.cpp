#include "glitch/scene/CBatchMesh.h"
#include "functions.h"
#include "globals.h"
#include "glitch/os/Timer.h"

unsigned int glitch::scene::CBatchMesh::getMeshBufferCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_20.end()) - reinterpret_cast<int>(&*m_unk_20.begin())) >> 2) * -0x33333333;
}

const glitch::core::aabbox3df &glitch::scene::CBatchMesh::getBoundingBox() const
{
    if (m_unk_74 || m_unk_68 && m_unk_6C != glitch::os::Timer::TickCount) {
        updateBoundingBox();
    }
    return m_unk_50;
}

void glitch::scene::CBatchMesh::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_unk_6C = glitch::os::Timer::TickCount;
    m_unk_50.MinEdge.X = value.MinEdge.X;
    m_unk_50.MinEdge.Y = value.MinEdge.Y;
    m_unk_50.MinEdge.Z = value.MinEdge.Z;
    m_unk_50.MaxEdge.X = value.MaxEdge.X;
    m_unk_50.MaxEdge.Y = value.MaxEdge.Y;
    m_unk_50.MaxEdge.Z = value.MaxEdge.Z;
}
