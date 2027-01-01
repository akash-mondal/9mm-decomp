#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CSceneNodeAnimatorRotation.h"
#include "glitch/core/math.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ISceneNode.h"



namespace glitch {
namespace scene {
E_SCENE_NODE_ANIMATOR_TYPE CSceneNodeAnimatorRotation::getType() const
{
    return static_cast<E_SCENE_NODE_ANIMATOR_TYPE>(3);
}
}
}

namespace glitch {
namespace scene {
CSceneNodeAnimatorRotation::~CSceneNodeAnimatorRotation()
{
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorRotation::animateNode(ISceneNode *node, unsigned int timeMs)
{
    if (node) {
        const unsigned int elapsed = timeMs - m_unk_1C;
        if (elapsed != 0) {
            core::quaternion rotation = node->getRotation();
            const float factor = elapsed / 10.0f;
            rotation = rotation + m_rotation * factor;
            node->setRotation(rotation);
            m_unk_1C = timeMs;
        }
    }
}
}
}

namespace glitch {
namespace scene {
ISceneNodeAnimator *CSceneNodeAnimatorRotation::createClone()
{
    CSceneNodeAnimatorRotation *animator = new CSceneNodeAnimatorRotation(m_unk_1C, m_rotation);
    return animator;
}
}
}

namespace glitch {
namespace scene {
CSceneNodeAnimatorRotation::CSceneNodeAnimatorRotation(unsigned int time, const core::quaternion &rotation)
    : m_rotation(rotation), m_unk_1C(time)
{
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorRotation::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *)
{
    m_rotation = in->getQuaternion("Rotation");
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorRotation::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *) const
{
    out->addQuaternion("Rotation", m_rotation);
}
}
}
