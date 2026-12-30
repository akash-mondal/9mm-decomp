#include "glitch/scene/CSceneNodeAnimatorFlyStraight.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNodeAnimator.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorFlyStraight::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(1);
}

glitch::scene::ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorFlyStraight::createClone()
{
    glitch::scene::CSceneNodeAnimatorFlyStraight *sceneNodeAnimatorFlyStraight = new glitch::scene::CSceneNodeAnimatorFlyStraight(m_unk_C, m_unk_18, m_timeForWay, m_loop, m_unk_38);
    return sceneNodeAnimatorFlyStraight;
}

void glitch::scene::CSceneNodeAnimatorFlyStraight::recalculateImidiateValues()
{
    float amount = m_unk_18.Z - m_unk_C.Z;
    float amount2 = m_unk_18.Y - m_unk_C.Y;
    float amount3 = m_unk_18.X - m_unk_C.X;
    m_unk_24.X = amount3;
    m_unk_24.Y = amount2;
    m_unk_24.Z = amount;
    m_unk_30 = sqrtf(amount3 * amount3 + amount2 * amount2 + amount * amount);
    &m_unk_24.normalize();
    m_unk_34 = m_unk_30 / static_cast<float>(m_timeForWay);
}
