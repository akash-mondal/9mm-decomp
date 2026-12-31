// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CDummyTransformationSceneNode.h"
#include "glitch/core/math.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/ISceneNode.h"

void glitch::scene::CDummyTransformationSceneNode::render(void *data)
{
}

glitch::core::matrix4 &glitch::scene::CDummyTransformationSceneNode::getRelativeTransformationMatrix()
{
    return m_relativeTransformationMatrix;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CDummyTransformationSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x796d6d64);
}

const glitch::core::aabbox3df &glitch::scene::CDummyTransformationSceneNode::getBoundingBox() const
{
    return m_boundingBox;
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
    return dummyTransformationSceneNode;
}

namespace glitch { namespace scene {

DEFINED_IN_HEADER(IDummyTransformationSceneNode::IDummyTransformationSceneNode(int id)
    : ISceneNode(id, core::vector3df(0.0f, 0.0f, 0.0f), core::quaternion(), core::vector3df(1.0f, 1.0f, 1.0f))
{
})

CDummyTransformationSceneNode::CDummyTransformationSceneNode(int id)
    : IDummyTransformationSceneNode(id), m_relativeTransformationMatrix(core::matrix4::EM4CONST_IDENTITY), m_boundingBox(-1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f)
{
    setAutomaticCulling(static_cast<E_CULLING_TYPE>(0));
}

void CDummyTransformationSceneNode::setRelativeTransformationMatrix(const core::matrix4 &matrix)
{
    m_relativeTransformationMatrix = matrix;
    setPosition(matrix.getTranslation());
    setRotation(core::quaternion(matrix));
    setScale(matrix.getScale());
}

}}
