#include "glitch/collada/CMesh.h"
#include "functions.h"
#include "globals.h"

glitch::collada::CMesh::~CMesh()
{
}

const glitch::core::aabbox3df &glitch::collada::CMesh::getBoundingBox() const
{
    return *&m_boundingBox;
}

int glitch::collada::CMesh::getType() const
{
    return 0;
}

unsigned int glitch::collada::CMesh::getMeshBufferCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_18.end()) - reinterpret_cast<int>(&*m_unk_18.begin())) >> 2) * -0x55555555;
}

void glitch::collada::CMesh::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_boundingBox.MinEdge.X = value.MinEdge.X;
    m_boundingBox.MinEdge.Y = value.MinEdge.Y;
    m_boundingBox.MinEdge.Z = value.MinEdge.Z;
    m_boundingBox.MaxEdge.X = value.MaxEdge.X;
    m_boundingBox.MaxEdge.Y = value.MaxEdge.Y;
    m_boundingBox.MaxEdge.Z = value.MaxEdge.Z;
}
