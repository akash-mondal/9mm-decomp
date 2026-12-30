#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"

CustomSceneNodeAnimatorSet::CustomSceneNodeAnimatorSet(
    const boost::intrusive_ptr<glitch::collada::CAnimationSet> &animationSet)
    : glitch::collada::CSceneNodeAnimatorSet(animationSet)
{
    m_unk_5C = false;
    m_unk_60 = 0;
    m_unk_64 = 0;
    m_unk_68 = -1;
    m_motionParam = 3;
    m_unk_70 = 0.0f;
    m_unk_74 = 0.0f;
    m_unk_78 = 0.0f;
    m_unk_7C = 0.0f;
    m_unk_80 = 0.0f;
    m_unk_84 = 0.0f;
    m_unk_88 = 0.0f;
    m_unk_8C = 0.0f;
    m_unk_90 = 0.0f;
    m_unk_94 = 0.0f;
    m_unk_98 = 0.0f;
    m_unk_9C = 0.0f;
    m_unk_A0 = -1;
    m_unk_A4 = 4;
    m_unk_A8 = 0.0f;
    m_unk_AC = 0.0f;
    m_unk_B0 = 0.0f;
    m_unk_B4 = 0.0f;
    m_unk_B8 = 0.0f;
    m_unk_BC = 0.0f;
    m_unk_C0 = 0.0f;
    m_unk_C4 = 0.0f;
    m_unk_C8 = 0.0f;
    m_unk_CC = 0.0f;
    m_unk_D0 = 0.0f;
    m_unk_D4 = 0.0f;
    m_deltaAnimator = false;
    m_unk_DC = 0;
    m_unk_E0 = 0;
}

int CustomSceneNodeAnimatorSet::getType() const
{
    return 0xb;
}

CustomSceneNodeAnimatorSet::~CustomSceneNodeAnimatorSet()
{
}
