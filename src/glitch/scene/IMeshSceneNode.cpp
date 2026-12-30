#include "glitch/ps/PSConstants.h"
#include "glitch/scene/IMeshSceneNode.h"
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace scene {
namespace {
const unsigned int CastsShadow = 0x800;
}
}
}

namespace glitch {
namespace scene {
void IMeshSceneNode::setNodeHierarchyAsShadowCaster(bool castsShadow)
{
    if (castsShadow)
        m_unk_108 |= CastsShadow;
    else
        m_unk_108 &= ~CastsShadow;
    ISceneNode::setNodeHierarchyAsShadowCaster(castsShadow);
}
}
}

glitch::scene::IMeshSceneNode::~IMeshSceneNode()
{
}
