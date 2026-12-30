#include "glitch/scene/CMeshSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/IMesh.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CMeshSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6873656d);
}

boost::intrusive_ptr<glitch::scene::IMesh> glitch::scene::CMeshSceneNode::getMesh() const
{
    glitch::scene::IMesh *a_mesh = m_mesh.get();
    return a_mesh;
}

unsigned int glitch::scene::CMeshSceneNode::getMaterialCount() const
{
    glitch::scene::IMesh *a_mesh = m_mesh.get();
    if (a_mesh) {
        return a_mesh->getMeshBufferCount();
    }
    return 0;
}
