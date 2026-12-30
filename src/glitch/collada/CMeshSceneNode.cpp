#include "glitch/collada/CMeshSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/IMesh.h"

char *glitch::collada::CMeshSceneNode::getUID() const
{
    if (m_node) {
        return reinterpret_cast<char *>(m_node->m_unk_0);
    }
    return reinterpret_cast<char *>(m_mesh.get()->m_unk_8);
}

void glitch::collada::CMeshSceneNode::setMesh(const boost::intrusive_ptr<glitch::scene::IMesh> &value)
{
}

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CMeshSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6d656164);
}

boost::intrusive_ptr<glitch::scene::IMesh> glitch::collada::CMeshSceneNode::getMesh() const
{
    glitch::scene::IMesh *a_mesh = m_mesh.get();
    return a_mesh;
}

glitch::collada::CMeshSceneNode::~CMeshSceneNode()
{
}
