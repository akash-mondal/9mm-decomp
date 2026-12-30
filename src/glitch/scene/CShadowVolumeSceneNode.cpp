#include "glitch/scene/CShadowVolumeSceneNode.h"
#include "glitch/io/IReadFile.h"
#include "glitch/core/aabbox3d.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CShadowVolumeSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x77646873);
}

const glitch::core::aabbox3df &glitch::scene::CShadowVolumeSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_boundingBox);
}

bool glitch::scene::CShadowVolumeSceneNode::load(glitch::io::IReadFile *readFile)
{
    return 0;
}
