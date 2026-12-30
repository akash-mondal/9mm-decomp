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

int CCylinderSceneNode::getType() const
{
    return 0x7963766e;
}

float *CCylinderSceneNode::getBoundingBox() const
{
    return const_cast<float *>(reinterpret_cast<const float *>(&m_boundingBox));
}
