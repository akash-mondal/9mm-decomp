#include "game/CBoxSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/video/SColor.h"

glitch::scene::E_SCENE_NODE_TYPE CBoxSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x7862766e);
}

int CBoxSceneNode::getMaterialCount()
{
    return 2;
}

const glitch::core::aabbox3df &CBoxSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_unk_124[0xc]);
}

void CBoxSceneNode::ChangeSize(const glitch::core::vector3df &vector3df2)
{
    m_unk_118.X = vector3df2.X;
    m_unk_118.Y = vector3df2.Y;
    m_unk_118.Z = vector3df2.Z;
    GenerateBoxVertices();
    UpdateVertexBuffer();
}

void CBoxSceneNode::SetFaceType(int value, int value2)
{
    if (static_cast<unsigned int>(value) <= 5) {
        m_unk_124[value + 6] = value2;
        GenerateBoxIndices();
        UpdateVertexBuffer();
    }
}

void CBoxSceneNode::ChangeFaceColor(int value, const glitch::video::SColor &color)
{
    if (static_cast<unsigned int>(value) <= 5) {
        *reinterpret_cast<glitch::video::SColor *>(&m_unk_124[value]) = color;
        GenerateBoxVertices();
        GenerateBoxIndices();
        UpdateVertexBuffer();
    }
}
