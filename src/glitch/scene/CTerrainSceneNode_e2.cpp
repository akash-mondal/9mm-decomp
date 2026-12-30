#include "glitch/scene/CTerrainSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CMesh.h"
#include "glitch/video/CMaterial.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CTerrainSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x72726574);
}

const glitch::core::vector3df &glitch::scene::CTerrainSceneNode::getPosition() const
{
    return m_terrainData.m_unk_4;
}

const glitch::core::quaternion &glitch::scene::CTerrainSceneNode::getRotation() const
{
    return m_terrainData.m_quaternion;
}

unsigned int glitch::scene::CTerrainSceneNode::getMaterialCount() const
{
    glitch::scene::CMesh *a_mesh = m_mesh.get();
    return a_mesh->getMeshBufferCount();
}

boost::intrusive_ptr<glitch::scene::CMeshBuffer> glitch::scene::CTerrainSceneNode::getRenderBuffer() const
{
    glitch::scene::CMeshBuffer *meshBuffer = m_meshBuffer.get();
    return meshBuffer;
}

boost::intrusive_ptr<glitch::video::CMaterial> glitch::scene::CTerrainSceneNode::getMaterial(unsigned int value) const
{
    return m_mesh->getMaterial(value);
}
