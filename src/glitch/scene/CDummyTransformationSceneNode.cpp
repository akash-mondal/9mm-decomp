#include "glitch/scene/CDummyTransformationSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/ISceneNode.h"

void glitch::scene::CDummyTransformationSceneNode::render(void *data)
{
}

glitch::core::matrix4 &glitch::scene::CDummyTransformationSceneNode::getRelativeTransformationMatrix()
{
    return *&m_relativeTransformationMatrix;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CDummyTransformationSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x796d6d64);
}

const glitch::core::aabbox3df &glitch::scene::CDummyTransformationSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_boundingBox);
}

glitch::scene::CDummyTransformationSceneNode::~CDummyTransformationSceneNode()
{
}

glitch::scene::ISceneNode *glitch::scene::CDummyTransformationSceneNode::clone()
{
    glitch::scene::CDummyTransformationSceneNode *dummyTransformationSceneNode = new glitch::scene::CDummyTransformationSceneNode(m_id);
    dummyTransformationSceneNode->cloneMembers(this);
    memcpy(&dummyTransformationSceneNode->m_relativeTransformationMatrix, &m_relativeTransformationMatrix, 0x41);
    dummyTransformationSceneNode->m_boundingBox = m_boundingBox;
    dummyTransformationSceneNode->m_unk_160 = m_unk_160;
    dummyTransformationSceneNode->m_unk_164 = m_unk_164;
    dummyTransformationSceneNode->m_unk_168 = m_unk_168;
    dummyTransformationSceneNode->m_unk_16C = m_unk_16C;
    dummyTransformationSceneNode->m_unk_170 = m_unk_170;
    return dummyTransformationSceneNode;
}
