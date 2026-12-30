#include "glitch/collada/CMeshSceneNode.h"
#include "functions.h"
#include "globals.h"

char *glitch::collada::CMeshSceneNode::getUID() const
{
    if (m_node) {
        return reinterpret_cast<char *>(m_node->m_unk_0);
    }
    return reinterpret_cast<char *>(m_mesh.get()->m_unk_8);
}
