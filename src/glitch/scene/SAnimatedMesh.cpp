#include "glitch/scene/SAnimatedMesh.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/IMesh.h"

unsigned int glitch::scene::SAnimatedMesh::getFrameCount() const
{
    return (reinterpret_cast<int>(&*m_unk_20.end()) - reinterpret_cast<int>(&*m_unk_20.begin())) >> 2;
}

glitch::scene::E_ANIMATED_MESH_TYPE glitch::scene::SAnimatedMesh::getMeshType() const
{
    return static_cast<glitch::scene::E_ANIMATED_MESH_TYPE>(m_meshType);
}

const glitch::core::aabbox3df &glitch::scene::SAnimatedMesh::getBoundingBox() const
{
    return *&m_boundingBox;
}

unsigned int glitch::scene::SAnimatedMesh::getMeshBufferCount() const
{
    boost::intrusive_ptr<glitch::scene::IMesh> *intrusive_ptr2 = &*m_unk_20.begin();
    if (intrusive_ptr2 != &*m_unk_20.end()) {
        return intrusive_ptr2->get()->getMeshBufferCount();
    }
    return 0;
}

void glitch::scene::SAnimatedMesh::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_boundingBox.MinEdge.X = value.MinEdge.X;
    m_boundingBox.MinEdge.Y = value.MinEdge.Y;
    m_boundingBox.MinEdge.Z = value.MinEdge.Z;
    m_boundingBox.MaxEdge.X = value.MaxEdge.X;
    m_boundingBox.MaxEdge.Y = value.MaxEdge.Y;
    m_boundingBox.MaxEdge.Z = value.MaxEdge.Z;
}
