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
