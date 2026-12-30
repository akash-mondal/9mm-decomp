#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ITriangleSelector.h"
#include "glitch/core/quaternion.h"

const boost::intrusive::list_impl<boost::intrusive::listopt<boost::intrusive::detail::base_hook_traits<glitch::scene::ISceneNode, boost::intrusive::list_node_traits<void *>, (boost::intrusive::link_mode_type)1, glitch::scene::ISceneNode, 1>, unsigned long, true> > &glitch::scene::ISceneNode::getChildren() const
{
    return m_children;
}

void glitch::scene::ISceneNode::setAutomaticCulling(glitch::scene::E_CULLING_TYPE value)
{
    m_automaticCulling = value;
}

glitch::scene::ITriangleSelector *glitch::scene::ISceneNode::getTriangleSelector() const
{
    return m_triangleSelector;
}

int glitch::scene::ISceneNode::getUserProperty() const
{
    return 0;
}

const glitch::core::vector3df &glitch::scene::ISceneNode::getPosition() const
{
    return *&m_position;
}

const glitch::core::quaternion &glitch::scene::ISceneNode::getRotation() const
{
    return m_rotation;
}

void glitch::scene::ISceneNode::notifyMaterialChanged()
{
}

bool glitch::scene::ISceneNode::isDebugObject() const
{
    return static_cast<bool>(static_cast<unsigned char>(m_unk_108 >> 7) & 1);
}

bool glitch::scene::ISceneNode::getUserPropertyStr() const
{
    return 0;
}

const glitch::core::vector3df &glitch::scene::ISceneNode::getScale() const
{
    return m_scale;
}

unsigned int glitch::scene::ISceneNode::getMaterialCount() const
{
    return 0;
}

void glitch::scene::ISceneNode::setIsDebugObject(bool value)
{
    if (value) {
        m_unk_108 = m_unk_108 | 0x80;
    } else {
        m_unk_108 = m_unk_108 & 0xffffff7f;
    }
}

void glitch::scene::ISceneNode::setRotation(const glitch::core::quaternion &value)
{
    m_rotation.X = value.X;
    m_rotation.Y = value.Y;
    m_rotation.Z = value.Z;
    m_rotation.W = value.W;
    m_unk_108 = m_unk_108 | 4;
}
