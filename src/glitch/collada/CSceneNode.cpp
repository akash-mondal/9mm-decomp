#include "glitch/collada/CSceneNode.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::CSceneNode::getUserProperty() const
{
    if (m_node) {
        return m_node->m_unk_48;
    }
    return 0;
}

int glitch::collada::CSceneNode::getScopeID() const
{
    if (m_node) {
        return m_node->m_unk_8;
    }
    return reinterpret_cast<int>("");
}
