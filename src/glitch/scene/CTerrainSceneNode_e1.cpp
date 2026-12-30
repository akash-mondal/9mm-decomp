#include "glitch/scene/CTerrainSceneNode.h"
#include "functions.h"
#include "globals.h"

const glitch::core::aabbox3df &glitch::scene::CTerrainSceneNode::getBoundingBox() const
{
    return *&m_terrainData.m_unk_54;
}
