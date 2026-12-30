#include "glitch/scene/SAnimatedMesh.h"
#include "functions.h"
#include "globals.h"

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
