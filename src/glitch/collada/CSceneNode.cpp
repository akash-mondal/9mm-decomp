#include "glitch/collada/CSceneNode.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::CSceneNode::getUserProperty() const
{
    if (m_node) {
        return reinterpret_cast<int>(m_node->m_unk_48);
    }
    return 0;
}

const char *glitch::collada::CSceneNode::getScopeID() const
{
    if (m_node) {
        return reinterpret_cast<const char *>(m_node->m_unk_8);
    }
    return "";
}

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6e656164);
}

char *glitch::collada::CSceneNode::getUID() const
{
    if (m_node) {
        return const_cast<char *>(m_node->m_unk_0);
    }
    return "";
}

glitch::collada::CSceneNode::~CSceneNode()
{
}
