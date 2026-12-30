#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "functions.h"
#include "globals.h"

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
