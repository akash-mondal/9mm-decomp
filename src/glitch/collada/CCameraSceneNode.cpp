#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CCameraSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x63656164);
}

glitch::scene::ISceneNode *glitch::collada::CCameraSceneNode::getTargetNode() const
{
    return m_targetNode;
}

char *glitch::collada::CCameraSceneNode::getUID() const
{
    return reinterpret_cast<char *>(m_camera->m_unk_0);
}
