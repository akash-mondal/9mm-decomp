#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"
#include "game/CGameObject.h"
#include "glitch/video/SColor.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CBillboardSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6c6c6962);
}

const glitch::core::dimension2df &glitch::scene::CBillboardSceneNode::getSize() const
{
    return *&m_size;
}

boost::intrusive_ptr<glitch::video::CMaterial> *glitch::scene::CBillboardSceneNode::getMaterial(unsigned int value)
{
    return &m_material;
}

unsigned int glitch::scene::CBillboardSceneNode::getMaterialCount() const
{
    return 1;
}

const glitch::core::aabbox3df &glitch::scene::CBillboardSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_boundingBox);
}

void glitch::scene::CBillboardSceneNode::getColor(glitch::video::SColor &color, glitch::video::SColor &color2) const
{
    *reinterpret_cast<CGameObject **>(color2.c) = m_shade_Down;
    *reinterpret_cast<CGameObject **>(color.c) = m_shade_Top;
}
