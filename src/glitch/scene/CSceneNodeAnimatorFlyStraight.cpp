#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CSceneNodeAnimatorFlyStraight.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"



namespace glitch {
namespace scene {
E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorFlyStraight::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(1);
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFlyStraight::animateNode(glitch::scene::ISceneNode *node, unsigned int timeMs)
{
	if (!node)
		return;

	unsigned int t = (timeMs-m_unk_38);

	core::vector3df pos = m_unk_C;

	if (!m_loop && t >= m_timeForWay)
		pos = m_unk_18;
	else
		pos += m_unk_24 * (float)fmod((float)t, (float)m_timeForWay) * m_unk_34;
	node->setPosition(pos);
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFlyStraight::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	m_unk_C = in->getVector3d("Start");
	m_unk_18 = in->getVector3d("End");
	m_timeForWay = in->getInt("TimeForWay");
	m_loop = in->getBool("Loop");

	recalculateImidiateValues();
}
}
}

namespace glitch {
namespace scene {
ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorFlyStraight::createClone()
{
    glitch::scene::CSceneNodeAnimatorFlyStraight *sceneNodeAnimatorFlyStraight = new glitch::scene::CSceneNodeAnimatorFlyStraight(m_unk_C, m_unk_18, m_timeForWay, m_loop, m_unk_38);
    return sceneNodeAnimatorFlyStraight;
}
}
}

namespace glitch {
namespace scene {
CSceneNodeAnimatorFlyStraight::CSceneNodeAnimatorFlyStraight(const glitch::core::vector3df &startPoint, const glitch::core::vector3df &endPoint, unsigned int timeForWay, bool loop, unsigned int now)
: m_unk_C(startPoint), m_unk_18(endPoint), m_unk_30(0.0f), m_unk_34(0.0f), m_unk_38(now), m_timeForWay(timeForWay), m_loop(loop)
{

	recalculateImidiateValues();
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFlyStraight::recalculateImidiateValues()
{
	m_unk_24 = m_unk_18 - m_unk_C;
	m_unk_30 = (float)m_unk_24.getLength();
	m_unk_24.normalize();

	m_unk_34 = m_unk_30 / m_timeForWay;
}
}
}

namespace glitch {
namespace scene {
CSceneNodeAnimatorFlyStraight::~CSceneNodeAnimatorFlyStraight()
{
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFlyStraight::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addVector3d("Start", m_unk_C);
	out->addVector3d("End", m_unk_18);
	out->addInt("TimeForWay", m_timeForWay);
	out->addBool("Loop", m_loop);
}
}
}
