#include "game/CCylinderSceneNode.h"

void CCylinderSceneNode::ChangeEvenFacesColor(const glitch::video::SColor &color)
{
    m_unk_120 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeBottomColor(const glitch::video::SColor &color)
{
    m_unk_11C = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeTopColor(const glitch::video::SColor &color)
{
    m_unk_118 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

glitch::scene::E_SCENE_NODE_TYPE CCylinderSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x7963766e);
}

const glitch::core::aabbox3df &CCylinderSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}
