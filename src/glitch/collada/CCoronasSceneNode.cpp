#include "glitch/collada/CCoronasSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CCoronasSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x736e7263);
}

const glitch::core::aabbox3df &glitch::collada::CCoronasSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_boundingBox);
}

bool glitch::collada::CCoronasSceneNode::onRegisterSceneNode()
{
    if (!isBlocked()) {
        m_sceneManager->registerNodeForRendering(this, m_unk_150, reinterpret_cast<void *>(1), static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3), 0, 0x7fffffff);
    }
    return 1;
}
