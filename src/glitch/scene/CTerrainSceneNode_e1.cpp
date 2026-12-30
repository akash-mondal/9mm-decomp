#include "glitch/scene/CTerrainSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"

const glitch::core::vector3df &glitch::scene::CTerrainSceneNode::getScale() const
{
    return m_terrainData.m_unk_2C;
}
