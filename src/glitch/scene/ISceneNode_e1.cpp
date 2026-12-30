#include "glitch/scene/ISceneNode.h"
#include "glitch/core/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "functions.h"
#include "globals.h"

const std::list<glitch::scene::ISceneNodeAnimator *, glitch::core::SAllocator<glitch::scene::ISceneNodeAnimator *> > &glitch::scene::ISceneNode::getAnimators() const
{
    return *&m_animators;
}

void glitch::scene::ISceneNode::setID(int value)
{
    m_id = value;
}

void glitch::scene::ISceneNode::onChangedSceneManager()
{
}

void glitch::scene::ISceneNode::notifyVisibilityChanged(bool enabled)
{
}

int glitch::scene::ISceneNode::getScopeID() const
{
    return reinterpret_cast<int>("");
}

int glitch::scene::ISceneNode::getID() const
{
    return m_id;
}

char *glitch::scene::ISceneNode::getUID() const
{
    return "";
}

int glitch::scene::ISceneNode::getRenderVertexCount(void *data) const
{
    return -1;
}
