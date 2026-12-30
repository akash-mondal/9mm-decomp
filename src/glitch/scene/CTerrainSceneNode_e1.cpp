#include "glitch/scene/CTerrainSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"

const glitch::core::aabbox3df &glitch::scene::CTerrainSceneNode::getBoundingBox() const
{
    return *&m_terrainData.m_unk_54;
}

const glitch::core::vector3df &glitch::scene::CTerrainSceneNode::getScale() const
{
    return m_terrainData.m_unk_2C;
}

void glitch::scene::CTerrainSceneNode::setScale(const glitch::core::vector3df &value)
{
    m_terrainData.m_unk_2C.X = value.X;
    m_terrainData.m_unk_2C.Y = value.Y;
    m_terrainData.m_unk_2C.Z = value.Z;
    applyTransformation();
    m_unk_1A7 = 1;
}

void glitch::scene::CTerrainSceneNode::setPosition(const glitch::core::vector3df &value)
{
    m_terrainData.m_unk_4.X = value.X;
    m_terrainData.m_unk_4.Y = value.Y;
    m_terrainData.m_unk_4.Z = value.Z;
    applyTransformation();
    m_unk_1A7 = 1;
}

bool glitch::scene::CTerrainSceneNode::onRegisterSceneNode()
{
    if (m_sceneManager->m_cameraSceneNode) {
        preRenderLODCalculations();
        preRenderIndicesCalculations();
        m_unk_1A7 = 0;
    }
    return 1;
}

void glitch::scene::CTerrainSceneNode::setRotation(const glitch::core::quaternion &value)
{
    m_terrainData.m_quaternion.X = value.X;
    m_terrainData.m_quaternion.Y = value.Y;
    m_terrainData.m_quaternion.Z = value.Z;
    m_terrainData.m_quaternion.W = value.W;
    applyTransformation();
    m_unk_1A7 = 1;
}
