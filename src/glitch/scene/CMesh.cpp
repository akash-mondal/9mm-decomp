#include "glitch/scene/CMesh.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::scene::CMesh::getMeshBufferCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_8.end()) - reinterpret_cast<int>(&*m_unk_8.begin())) >> 2) * -0x55555555;
}

const glitch::core::aabbox3df &glitch::scene::CMesh::getBoundingBox() const
{
    return m_boundingBox;
}

void glitch::scene::CMesh::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_boundingBox.MinEdge.X = value.MinEdge.X;
    m_boundingBox.MinEdge.Y = value.MinEdge.Y;
    m_boundingBox.MinEdge.Z = value.MinEdge.Z;
    m_boundingBox.MaxEdge.X = value.MaxEdge.X;
    m_boundingBox.MaxEdge.Y = value.MaxEdge.Y;
    m_boundingBox.MaxEdge.Z = value.MaxEdge.Z;
}

glitch::scene::CMesh::~CMesh()
{
}
