#include "glitch/scene/CEmptySceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNode.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CEmptySceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x79746d65);
}

const glitch::core::aabbox3df &glitch::scene::CEmptySceneNode::getBoundingBox() const
{
    return *&m_boundingBox;
}

void glitch::scene::CEmptySceneNode::render(void *data)
{
}

glitch::scene::ISceneNode *glitch::scene::CEmptySceneNode::clone()
{
    glitch::scene::CEmptySceneNode *emptySceneNode = new glitch::scene::CEmptySceneNode(m_id);
    emptySceneNode->cloneMembers(this);
    emptySceneNode->m_boundingBox.MinEdge.X = m_boundingBox.MinEdge.X;
    emptySceneNode->m_boundingBox.MinEdge.Y = m_boundingBox.MinEdge.Y;
    emptySceneNode->m_boundingBox.MinEdge.Z = m_boundingBox.MinEdge.Z;
    emptySceneNode->m_boundingBox.MaxEdge.X = m_boundingBox.MaxEdge.X;
    emptySceneNode->m_boundingBox.MaxEdge.Y = m_boundingBox.MaxEdge.Y;
    emptySceneNode->m_boundingBox.MaxEdge.Z = m_boundingBox.MaxEdge.Z;
    return emptySceneNode;
}

glitch::scene::CEmptySceneNode::CEmptySceneNode(int id)
    : glitch::scene::ISceneNode(id)
{
    setAutomaticCulling(glitch::scene::ECT_FALSE);
}
