#include "glitch/scene/CAnimatedMeshSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/IAnimatedMesh.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CAnimatedMeshSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x68736d61);
}

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> glitch::scene::CAnimatedMeshSceneNode::getMesh() const
{
    glitch::scene::IAnimatedMesh *animatedMesh = m_unk_118.get();
    return animatedMesh;
}
