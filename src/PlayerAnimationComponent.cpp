#include "glitch/ps/PSConstants.h"
#include "game/PlayerAnimationComponent.h"
#include "game/BlendController.h"
#include "game/CComponentPlayerAnimation.h"
#include "game/CContainerAnimFile_.h"
#include "game/CContainerFilterNode.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "game/VoxSoundManager.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CSceneNodeAnimatorAdditive.h"
#include "glitch/collada/CSceneNodeAnimatorDelta.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SChannel.h"
#include "glitch/collada/STriggeredEvent.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ITimelineController.h"
#include "globals.h"
#include "functions.h"
#include <algorithm>
// Gameplay/Core/Components/Player/PlayerAnimationComponent.cpp


static const char SOURCE_FILE[] = "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerAnimationComponent.cpp";

// the last blend nodes of the animation tree
enum {
    AnimStateNode = 22,
    ShootingNode = 23,
    HurtNode = 24,
    NODE_COUNT = 26
};

static const int FLAT_ANIMATORS = 5;
static const float MAX_HEAD_OFFSET = 10.0f;

void CComponentPlayerAnimation::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    int count = stream->ReadInt();
    m_unk_8.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_8.push_back(CContainerAnimFile_());
        stream->ReadString(m_unk_8.back().m_unk_0);
    }
}

CComponentPlayerAnimation::~CComponentPlayerAnimation()
{
}


CComponentPlayerAnimation::CComponentPlayerAnimation() throw()
{
}

void PlayerAnimationComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentPlayerAnimation = new CComponentPlayerAnimation();
        m_componentPlayerAnimation->Load(stream);
    } else {
        m_componentPlayerAnimation = static_cast<CComponentPlayerAnimation *>(m_unk_8);
    }
    if (m_componentPlayerAnimation == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x56b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerAnimationComponent.cpp");
    }
    ConstructAnimators();
}

void PlayerAnimationComponent::ConstructAnimators()
{
    if (!IComponent::m_gameObject)
        printf("assert %s failed(%d) %s\n", "m_pObject", 856, SOURCE_FILE);
    m_unk_10 = IComponent::m_gameObject->GetSceneNode();
    if (!m_unk_10)
        printf("assert %s failed(%d) %s\n", "m_animatedNode", 859, SOURCE_FILE);
    m_unk_10->removeAnimators();

    m_animationSet = new glitch::collada::CAnimationSet;
    for (int i = 0; i < m_componentPlayerAnimation->m_unk_8.size(); ++i) {
        const glitch::core::stringc &fileName = m_componentPlayerAnimation->m_unk_8[i].m_unk_0;
        if (fileName.size()) {
            glitch::collada::CColladaDatabase database(fileName.c_str(), &glitch::collada::CColladaDatabase::DefaultFactory);
            m_animationSet->addAnimationLibrary(database);
        }
    }
    m_animationSet->compile();

    ConstructFilters();

    m_unk_34.resize(1);
    m_unk_1C.resize(152);
    m_unk_28.resize(NODE_COUNT);
    m_unk_7C.resize(NODE_COUNT);

    for (int i = 0; i < m_unk_1C.size(); ++i) {
        m_unk_1C[i] = new CustomSceneNodeAnimatorSet(m_animationSet);
        m_unk_1C[i]->getTimelineCtrl()->setEndCallback(StateAnimFinishedCallback, this);
        m_unk_1C[i]->setEventCallback(AnimationEventCallback, this);
    }
    for (int i = 0; i < m_unk_28.size(); ++i)
        m_unk_28[i] = new CustomSceneNodeAnimatorBlender;
    for (int i = 0; i < m_unk_34.size(); ++i)
        m_unk_34[i] = new CustomSceneNodeAnimatorMixer;
    for (int i = 0; i < m_unk_40.size(); ++i)
        m_unk_40[i] = new glitch::collada::CSceneNodeAnimatorAdditive;
    for (int i = 0; i < m_unk_4C.size(); ++i)
        m_unk_4C[i] = new glitch::collada::CSceneNodeAnimatorDelta(m_animationSet);
    for (int i = 0; i < m_unk_7C.size(); ++i)
        m_unk_7C[i] = new BlendController;

    SetMotionNode("Bip01-node");
    for (int i = 0; i < m_unk_1C.size(); ++i)
        m_unk_1C[i]->setMotionNode("Bip01-node");

    m_unk_1A8 = 0;
    m_unk_1AC = 0;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(0);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(0);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(0);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(0);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 250);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 250);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 250);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 250);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC]->setMotionParam(0);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC]->setMotionParam(0);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC]->setMotionParam(0);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC]->setMotionParam(0);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 12;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 500);
        m_unk_7C[m_unk_1A8]->setSpeed(0.85f);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 12;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 500);
        m_unk_7C[m_unk_1A8]->setSpeed(0.85f);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 12;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 500);
        m_unk_7C[m_unk_1A8]->setSpeed(0.85f);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 12;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 500);
        m_unk_7C[m_unk_1A8]->setSpeed(0.85f);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 250);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 4;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 250);
    }
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    ++m_unk_1AC;
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 18;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 100);
    }
    ++m_unk_1A8;

    m_unk_174 = m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_18C = m_unk_1C[m_unk_1AC];
    m_unk_1C[m_unk_1AC++]->getTimelineCtrl()->setEndCallback(CustomAnim1FinishedCallback, this);
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->setWeight(0, 1.0f);
    m_unk_7C[m_unk_1A8]->setTransition(0, 50);
    ++m_unk_1A8;

    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_190 = m_unk_1C[m_unk_1AC];
    m_unk_1C[m_unk_1AC++]->getTimelineCtrl()->setEndCallback(CustomAnim2FinishedCallback, this);
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->setWeight(0, 1.0f);
    m_unk_7C[m_unk_1A8]->setTransition(0, 50);
    ++m_unk_1A8;

    m_unk_170 = m_unk_1AC;
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(7);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(7);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(7);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(7);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_1C[m_unk_1AC++]->setMotionParam(7);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->m_unk_4 = 21;
    for (int i = 0; i < (int)m_unk_28[m_unk_1A8]->m_unk_28.size(); ++i) {
        m_unk_7C[m_unk_1A8]->setWeight(i, i == 1 ? 1.0f : 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 20);
    }
    ++m_unk_1A8;

    if (m_unk_1A8 != AnimStateNode)
        printf("assert %s failed(%d) %s\n", "blend == AnimStateNode", 1194, SOURCE_FILE);
    m_unk_14C = AnimStateNode;
    for (int i = 0; i < AnimStateNode; ++i)
        m_unk_28[m_unk_1A8]->addAnimator(m_unk_28[i]);
    m_unk_28[m_unk_1A8]->fakeCompile();
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    for (int i = 0; i < AnimStateNode; ++i) {
        m_unk_7C[i]->m_blendController = m_unk_7C[m_unk_1A8];
        m_unk_7C[m_unk_1A8]->setWeight(i, 0.0f);
        m_unk_7C[m_unk_1A8]->setTransition(i, 50);
    }
    ++m_unk_1A8;

    for (int i = 0; i < m_unk_1AC; ++i)
        m_unk_1C[i]->removeBuffers();

    m_customSceneNodeAnimatorBlender = new CustomSceneNodeAnimatorBlender;
    m_unk_5C.resize(FLAT_ANIMATORS);
    m_unk_68.resize(FLAT_ANIMATORS);
    for (int i = 0; i < m_unk_5C.size(); ++i) {
        m_unk_5C[i] = new CustomSceneNodeAnimatorSet(m_animationSet);
        m_unk_5C[i]->getTimelineCtrl()->setEndCallback(StateAnimFinishedCallback, this);
        m_unk_5C[i]->setEventCallback(AnimationEventCallback, this);
        m_customSceneNodeAnimatorBlender->addAnimator(m_unk_5C[i]);
    }
    m_customSceneNodeAnimatorBlender->compile(NULL);

    if (m_unk_1A8 != ShootingNode)
        printf("assert %s failed(%d) %s\n", "blend == ShootingNode", 1228, SOURCE_FILE);
    m_unk_28[m_unk_1A8]->addAnimator(m_customSceneNodeAnimatorBlender);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_78 = m_unk_1C[m_unk_1AC];
    m_unk_28[m_unk_1A8]->compile(NULL);
    m_unk_28[m_unk_1A8]->setAdditiveAnimator(true);
    m_unk_1C[m_unk_1AC]->setDeltaAnimator(true);
    m_unk_1C[m_unk_1AC]->getTimelineCtrl()->setEndCallback(ShootAnimFinishedCallback, this);
    ++m_unk_1AC;
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->setWeight(0, 1.0f);
    m_unk_7C[m_unk_1A8]->setWeight(1, 0.0f);
    ++m_unk_1A8;

    if (m_unk_1A8 != HurtNode)
        printf("assert %s failed(%d) %s\n", "blend == HurtNode", 1247, SOURCE_FILE);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_7C[ShootingNode]->m_rootAnimator);
    m_unk_28[m_unk_1A8]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_28[m_unk_1A8]->compile(NULL);
    m_unk_28[m_unk_1A8]->setAdditiveAnimator(true);
    m_unk_1C[m_unk_1AC]->setDeltaAnimator(true);
    m_unk_1C[m_unk_1AC]->getTimelineCtrl()->setEndCallback(HurtAnimFinishedCallback, this);
    ++m_unk_1AC;
    m_unk_7C[m_unk_1A8]->init(m_unk_28[m_unk_1A8], this);
    m_unk_7C[m_unk_1A8]->setWeight(0, 1.0f);
    m_unk_7C[m_unk_1A8]->setWeight(1, 0.0f);
    ++m_unk_1A8;

    m_unk_34[0]->addAnimator(m_unk_28[HurtNode]);
    m_unk_34[0]->addAnimator(m_unk_1C[m_unk_1AC]);
    m_unk_34[0]->compile(NULL);
    m_unk_74 = m_unk_1C[m_unk_1AC];
    m_unk_1C[m_unk_1AC]->getTimelineCtrl()->setEndCallback(TorsoAnimFinishedCallback, this);
    m_unk_34[0]->AddFilter(1, m_unk_88);
    m_unk_1C[m_unk_1AC]->CompileFilter(m_unk_88, m_unk_1C[m_unk_1AC]);
    m_unk_7C[m_unk_1A8]->init(m_unk_34[0], this);
    m_unk_7C[m_unk_1A8]->setWeight(0, 1.0f);
    m_unk_7C[m_unk_1A8]->setWeight(1, 0.0f);
    ++m_unk_1AC;
    ++m_unk_1A8;

    m_customSceneNodeAnimatorMixer = m_unk_34[0];
    m_customSceneNodeAnimatorMixer->onBind(m_unk_10);
    SetCurrentWeaponAnimationGroup(1);
    m_unk_178 = m_unk_10->getSceneNodeFromUID("Bip01_Head-node");
    ResetComponent();
}

void PlayerAnimationComponent::ConstructFilters()
{
    m_unk_88.resize(26);
    m_unk_88[0].m_unk_4 = 0.0f;
    m_unk_88[0].m_unk_0 = "Bip01_Spine-node";
    m_unk_88[1].m_unk_4 = 0.5f;
    m_unk_88[1].m_unk_0 = "Bip01_Spine1-node";
    m_unk_88[2].m_unk_4 = 1.0f;
    m_unk_88[2].m_unk_0 = "Bip01_Head-node";
    m_unk_88[3].m_unk_4 = 1.0f;
    m_unk_88[3].m_unk_0 = "Bip01_Neck-node";
    m_unk_88[4].m_unk_4 = 1.0f;
    m_unk_88[4].m_unk_0 = "Bip01_Prop1-node";
    m_unk_88[5].m_unk_4 = 1.0f;
    m_unk_88[5].m_unk_0 = "Bip01_Prop2-node";
    m_unk_88[6].m_unk_4 = 1.0f;
    m_unk_88[6].m_unk_0 = "Bip01_L_Clavicle-node";
    m_unk_88[7].m_unk_4 = 1.0f;
    m_unk_88[7].m_unk_0 = "Bip01_L_Finger0-node";
    m_unk_88[8].m_unk_4 = 1.0f;
    m_unk_88[8].m_unk_0 = "Bip01_L_Finger01-node";
    m_unk_88[9].m_unk_4 = 1.0f;
    m_unk_88[9].m_unk_0 = "Bip01_L_Finger1-node";
    m_unk_88[10].m_unk_4 = 1.0f;
    m_unk_88[10].m_unk_0 = "Bip01_L_Finger11-node";
    m_unk_88[11].m_unk_4 = 1.0f;
    m_unk_88[11].m_unk_0 = "Bip01_L_Finger2-node";
    m_unk_88[12].m_unk_4 = 1.0f;
    m_unk_88[12].m_unk_0 = "Bip01_L_Finger21-node";
    m_unk_88[13].m_unk_4 = 1.0f;
    m_unk_88[13].m_unk_0 = "Bip01_L_Forearm-node";
    m_unk_88[14].m_unk_4 = 1.0f;
    m_unk_88[14].m_unk_0 = "Bip01_L_Hand-node";
    m_unk_88[15].m_unk_4 = 1.0f;
    m_unk_88[15].m_unk_0 = "Bip01_L_UpperArm-node";
    m_unk_88[16].m_unk_4 = 1.0f;
    m_unk_88[16].m_unk_0 = "Bip01_R_Clavicle-node";
    m_unk_88[17].m_unk_4 = 1.0f;
    m_unk_88[17].m_unk_0 = "Bip01_R_Finger0-node";
    m_unk_88[18].m_unk_4 = 1.0f;
    m_unk_88[18].m_unk_0 = "Bip01_R_Finger01-node";
    m_unk_88[19].m_unk_4 = 1.0f;
    m_unk_88[19].m_unk_0 = "Bip01_R_Finger1-node";
    m_unk_88[20].m_unk_4 = 1.0f;
    m_unk_88[20].m_unk_0 = "Bip01_R_Finger11-node";
    m_unk_88[21].m_unk_4 = 1.0f;
    m_unk_88[21].m_unk_0 = "Bip01_R_Finger2-node";
    m_unk_88[22].m_unk_4 = 1.0f;
    m_unk_88[22].m_unk_0 = "Bip01_R_Finger21-node";
    m_unk_88[23].m_unk_4 = 1.0f;
    m_unk_88[23].m_unk_0 = "Bip01_R_Forearm-node";
    m_unk_88[24].m_unk_4 = 1.0f;
    m_unk_88[24].m_unk_0 = "Bip01_R_Hand-node";
    m_unk_88[25].m_unk_4 = 1.0f;
    m_unk_88[25].m_unk_0 = "Bip01_R_UpperArm-node";

    m_unk_94.resize(39);
    m_unk_94[0].m_unk_4 = 1.0f;
    m_unk_94[0].m_unk_0 = "Bip01-node";
    m_unk_94[1].m_unk_4 = 1.0f;
    m_unk_94[1].m_unk_0 = "Bip01_Footsteps-node";
    m_unk_94[2].m_unk_4 = 1.0f;
    m_unk_94[2].m_unk_0 = "Bip01_Head-node";
    m_unk_94[3].m_unk_4 = 1.0f;
    m_unk_94[3].m_unk_0 = "Bip01_L_Calf-node";
    m_unk_94[4].m_unk_4 = 1.0f;
    m_unk_94[4].m_unk_0 = "Bip01_L_Clavicle-node";
    m_unk_94[5].m_unk_4 = 1.0f;
    m_unk_94[5].m_unk_0 = "Bip01_L_Finger0-node";
    m_unk_94[6].m_unk_4 = 1.0f;
    m_unk_94[6].m_unk_0 = "Bip01_L_Finger01-node";
    m_unk_94[7].m_unk_4 = 1.0f;
    m_unk_94[7].m_unk_0 = "Bip01_L_Finger1-node";
    m_unk_94[8].m_unk_4 = 1.0f;
    m_unk_94[8].m_unk_0 = "Bip01_L_Finger11-node";
    m_unk_94[9].m_unk_4 = 1.0f;
    m_unk_94[9].m_unk_0 = "Bip01_L_Finger2-node";
    m_unk_94[10].m_unk_4 = 1.0f;
    m_unk_94[10].m_unk_0 = "Bip01_L_Finger21-node";
    m_unk_94[11].m_unk_4 = 1.0f;
    m_unk_94[11].m_unk_0 = "Bip01_L_Foot-node";
    m_unk_94[12].m_unk_4 = 1.0f;
    m_unk_94[12].m_unk_0 = "Bip01_L_Forearm-node";
    m_unk_94[13].m_unk_4 = 1.0f;
    m_unk_94[13].m_unk_0 = "Bip01_L_Hand-node";
    m_unk_94[14].m_unk_4 = 1.0f;
    m_unk_94[14].m_unk_0 = "Bip01_L_Thigh-node";
    m_unk_94[15].m_unk_4 = 1.0f;
    m_unk_94[15].m_unk_0 = "Bip01_L_Toe0-node";
    m_unk_94[16].m_unk_4 = 1.0f;
    m_unk_94[16].m_unk_0 = "Bip01_L_UpperArm-node";
    m_unk_94[17].m_unk_4 = 1.0f;
    m_unk_94[17].m_unk_0 = "Bip01_Neck-node";
    m_unk_94[18].m_unk_4 = 1.0f;
    m_unk_94[18].m_unk_0 = "Bip01_Prop1-node";
    m_unk_94[19].m_unk_4 = 1.0f;
    m_unk_94[19].m_unk_0 = "Bip01_Prop2-node";
    m_unk_94[20].m_unk_4 = 1.0f;
    m_unk_94[20].m_unk_0 = "Bip01_R_Calf-node";
    m_unk_94[21].m_unk_4 = 1.0f;
    m_unk_94[21].m_unk_0 = "Bip01_R_Clavicle-node";
    m_unk_94[22].m_unk_4 = 1.0f;
    m_unk_94[22].m_unk_0 = "Bip01_R_Finger0-node";
    m_unk_94[23].m_unk_4 = 1.0f;
    m_unk_94[23].m_unk_0 = "Bip01_R_Finger01-node";
    m_unk_94[24].m_unk_4 = 1.0f;
    m_unk_94[24].m_unk_0 = "Bip01_R_Finger1-node";
    m_unk_94[25].m_unk_4 = 1.0f;
    m_unk_94[25].m_unk_0 = "Bip01_R_Finger11-node";
    m_unk_94[26].m_unk_4 = 1.0f;
    m_unk_94[26].m_unk_0 = "Bip01_R_Finger2-node";
    m_unk_94[27].m_unk_4 = 1.0f;
    m_unk_94[27].m_unk_0 = "Bip01_R_Finger21-node";
    m_unk_94[28].m_unk_4 = 1.0f;
    m_unk_94[28].m_unk_0 = "Bip01_R_Foot-node";
    m_unk_94[29].m_unk_4 = 1.0f;
    m_unk_94[29].m_unk_0 = "Bip01_R_Forearm-node";
    m_unk_94[30].m_unk_4 = 1.0f;
    m_unk_94[30].m_unk_0 = "Bip01_R_Hand-node";
    m_unk_94[31].m_unk_4 = 1.0f;
    m_unk_94[31].m_unk_0 = "Bip01_R_Thigh-node";
    m_unk_94[32].m_unk_4 = 1.0f;
    m_unk_94[32].m_unk_0 = "Bip01_R_Toe0-node";
    m_unk_94[33].m_unk_4 = 1.0f;
    m_unk_94[33].m_unk_0 = "Bip01_R_UpperArm-node";
    m_unk_94[34].m_unk_4 = 1.0f;
    m_unk_94[34].m_unk_0 = "Bip01_Spine-node";
    m_unk_94[35].m_unk_4 = 1.0f;
    m_unk_94[35].m_unk_0 = "Bip01_Spine1-node";
    m_unk_94[36].m_unk_4 = 1.0f;
    m_unk_94[36].m_unk_0 = "blink-node";
    m_unk_94[37].m_unk_4 = 1.0f;
    m_unk_94[37].m_unk_0 = "lower_jaw-node";
    m_unk_94[38].m_unk_4 = 1.0f;
    m_unk_94[38].m_unk_0 = "middle_jaw-node";
}

PlayerAnimationComponent::PlayerAnimationComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_10(NULL), m_animationSet(NULL), m_customSceneNodeAnimatorMixer(NULL), m_unk_13C(NULL),
      m_unk_140(-1), m_unk_150(0.0f, 0.0f, 0.0f), m_unk_168(0), m_unk_16C(false), m_unk_16D(false), m_unk_16E(false),
      m_unk_16F(true), m_unk_170(0), m_unk_174(0), m_unk_178(NULL), m_unk_17C(0.0f), m_unk_180(0.0f), m_unk_184(1.0f),
      m_gameObject(NULL), m_unk_194(0), m_unk_198(false), m_unk_199(false), m_unk_19C(-1), m_unk_1A0(0), m_unk_1A4(false),
      m_componentPlayerAnimation(NULL)
{
}

PlayerAnimationComponent::~PlayerAnimationComponent()
{
    m_unk_10 = NULL;

    int i;
    for (i = 0; i < m_unk_1C.size(); ++i)
        m_unk_1C[i]->drop();
    m_unk_1C.resize(0);
    for (i = 0; i < m_unk_28.size(); ++i)
        m_unk_28[i]->drop();
    m_unk_28.resize(0);
    for (i = 0; i < m_unk_34.size(); ++i)
        m_unk_34[i]->drop();
    m_unk_34.resize(0);
    for (i = 0; i < m_unk_4C.size(); ++i)
        m_unk_4C[i]->drop();
    m_unk_4C.resize(0);
    for (i = 0; i < m_unk_40.size(); ++i)
        m_unk_40[i]->drop();
    m_unk_40.resize(0);
    for (i = 0; i < m_unk_7C.size(); ++i)
        delete m_unk_7C[i];
    m_unk_7C.resize(0);

    if (m_customSceneNodeAnimatorBlender) {
        m_customSceneNodeAnimatorBlender->drop();
        m_customSceneNodeAnimatorBlender = NULL;
    }
    for (i = 0; i < m_unk_5C.size(); ++i)
        m_unk_5C[i]->drop();
    m_unk_5C.resize(0);

    if (m_animationSet) {
        m_animationSet->drop();
        m_animationSet = NULL;
    }

    if (m_componentPlayerAnimation && m_componentPlayerAnimation != m_unk_8)
        delete m_componentPlayerAnimation;
}

void PlayerAnimationComponent::SetupCustomEvents()
{
    if (m_unk_1A4) {
        return;
    }
    m_unk_1A4 = true;

    int stepStates[] = { 4, 5, 7, 16, 17 };
    for (int i = 0; i < 5; ++i) {
        if (stepStates[i] == 16) {
            m_unk_7C[16]->addEvent("MC_SND_STEP", 3.0f / 44.0f);
            m_unk_7C[16]->addEvent("MC_SND_STEP", 3.0f / 44.0f + 0.5f);
        } else if (stepStates[i] == 17) {
            for (int step = 0; step < 4; ++step) {
                m_unk_7C[17]->addEvent("MC_SND_STEP", 3.0f / 44.0f + step * 0.25f);
            }
        } else {
            BlendController *&controller = m_unk_7C[stepStates[i]];
            controller->addEvent("MC_SND_STEP", 1.0f / 14.0f);
            controller->addEvent("MC_SND_STEP", 1.0f / 14.0f + 0.5f);
        }
    }

    m_unk_7C[18]->addEvent("JUMP_SLOW_START", 0.09f);
    m_unk_7C[18]->addEvent("MC_BODY_ROLL", 0.5f);
    m_unk_7C[21]->addEvent("FREE_LOOK_FALL_ALMOST_DONE", 0.5f);
    m_unk_7C[19]->addEvent("SPECIAL_JUMP_START_CAMERA_ROTATE", 0.91f);
    m_unk_7C[20]->addEvent("SPECIAL_JUMP_START_CAMERA_ROTATE", 0.91f);
}

void BlendController::addEvent(const char *name, float time)
{
    Event event = { name, time };
    m_unk_34.push_back(event);
    std::sort(m_unk_34.begin(), m_unk_34.end());
}

void PlayerAnimationComponent::Update(int dt)
{
    updateAnimationTree(dt);

    if (IComponent::m_gameObject->m_unk_175) {
        m_unk_13C->updateAbsolutePosition(true);
        glitch::core::vector3df distance = m_unk_13C->getAbsolutePosition() - m_unk_178->getAbsolutePosition();
        glitch::core::vector2df offset(distance.X, distance.Y);
        float length = sqrtf(offset.X * offset.X + offset.Y * offset.Y);
        if (length > MAX_HEAD_OFFSET) {
            offset *= (length - MAX_HEAD_OFFSET) / length;
            offset.rotateBy(-IComponent::m_gameObject->m_unk_64.Z);
            distance.set(offset.X, offset.Y, 0.0f);
            m_unk_13C->setPosition(m_unk_13C->getPosition() + distance);
        }
    }

    for (int i = 0; i < (int)m_unk_15C.size(); ++i)
        HandleEvents(m_unk_15C[i].c_str());
    m_unk_15C.clear();

    {
        glitch::core::vector3df motion = m_unk_150;
        for (int i = 0; i < m_unk_D4.m_unk_30; ++i)
            m_unk_D4.pad_0[i]->OnEvent(2, &motion);
    }

    if (!m_unk_178)
        return;

    if (m_gameObject) {
        float maxAngle = 50.0f;
        CGameObject *object = IComponent::m_gameObject;
        glitch::core::vector3df front = object->m_unk_A8;
        glitch::core::vector3df right = object->m_unk_9C;
        glitch::core::vector3df target = m_gameObject->GetPosition();
        glitch::core::vector3df direction = target - m_unk_178->getAbsolutePosition();
        direction.Z = 0.0f;
        direction.normalize();
        float angle = acos(front.dotProduct(direction)) * glitch::core::RADTODEG;
        if (angle < 120.0f && angle > -120.0f) {
            float side = acos(right.dotProduct(direction)) * glitch::core::RADTODEG;
            if (side <= 90.0f)
                angle = -angle;
            m_unk_180 = angle;
        }
        m_unk_184 = 0.23f;
        m_unk_180 = glitch::core::clamp(m_unk_180, -maxAngle, maxAngle);
    }

    if (m_unk_17C != m_unk_180
        && (m_unk_17C < m_unk_180 ? (m_unk_17C += dt * m_unk_184) > m_unk_180 : (m_unk_17C -= dt * m_unk_184) < m_unk_180))
        m_unk_17C = m_unk_180;

    glitch::core::matrix4 transformation(m_unk_178->getRelativeTransformation());
    glitch::core::vector3df rotation = transformation.getRotationDegrees();
    rotation.X += m_unk_17C;
    transformation.setRotationDegrees(rotation);
    m_unk_178->setRelativeTransformation(transformation);
}

void PlayerAnimationComponent::updateAnimationTree(int dt)
{
    m_unk_7C[m_unk_14C]->updateSync(m_unk_168);
    for (int i = 0; i < m_unk_7C.size(); ++i)
        m_unk_7C[i]->update(dt);

    m_unk_16C = false;
    m_unk_16D = false;
    m_unk_16E = false;
    m_unk_168 += dt;

    for (int i = 0; i < FLAT_ANIMATORS; ++i)
        m_customSceneNodeAnimatorBlender->m_unk_34[i] = 0.0f;
    updateFlatTree(m_unk_7C[m_unk_14C]->getRootAnimator(), 1.0f);
    m_customSceneNodeAnimatorMixer->animateNode(NULL, m_unk_168);

    m_unk_150 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < FLAT_ANIMATORS; ++i) {
        if (m_customSceneNodeAnimatorBlender->m_unk_34[i] > 0.0f && m_unk_68[i]) {
            CustomSceneNodeAnimatorSet *animator = static_cast<CustomSceneNodeAnimatorSet *>(m_customSceneNodeAnimatorBlender->m_unk_28[i]);
            m_unk_68[i]->duplicate(animator);
            glitch::core::vector3df offset = animator->getMotionNodeOffset();
            m_unk_150 += offset * m_customSceneNodeAnimatorBlender->m_unk_34[i];
        }
    }

    m_unk_7C[m_unk_14C]->checkEvents();
}

void BlendController::checkEvents()
{
    int i = 0;
    CustomSceneNodeAnimatorSet *activeSet = NULL;
    for (; i < m_unk_8; ++i) {
        if (m_rootAnimator->m_unk_34[i] > 0.0f) {
            CustomSceneNodeAnimatorBlender *blender = getBlendAnimator(i);
            if (blender && blender->hasBlendController())
                blender->m_blendController->checkEvents();
            if (!activeSet)
                activeSet = getSetAnimator(i);
        }
    }

    if (m_unk_34.size() == 0)
        return;
    if (!activeSet)
        return;

    glitch::collada::CTimelineController *timeline = static_cast<glitch::collada::CTimelineController *>(activeSet->getTimelineCtrl());
    float time = timeline->getProgress();
    if (timeline->m_unk_40 == 0) {
        sendEvenents(m_unk_40, time);
    } else if (timeline->m_unk_40 == 1) {
        sendEvenents(m_unk_40, 1.0f);
        sendEvenents(-0.001f, time);
    }
    m_unk_40 = time;
}

void BlendController::sendEvenents(float from, float to)
{
    Event first = { "", from };
    Event last = { "", to };
    int firstIndex = std::upper_bound(m_unk_34.begin(), m_unk_34.end(), first) - m_unk_34.begin();
    int lastIndex = std::upper_bound(m_unk_34.begin(), m_unk_34.end(), last) - m_unk_34.begin();

    for (int i = firstIndex; i < lastIndex; ++i)
        m_playerAnimationComponent->HandleEvents(m_unk_34[i].m_unk_0.c_str());
}

void PlayerAnimationComponent::HandleEvents(const char *eventName)
{
    const char *event = eventName;
    for (int i = 0; i < m_unk_108.m_unk_30; ++i)
        m_unk_108.pad_0[i]->OnEvent(5, &event);

    if (strncmp(eventName, "SFX_", 4) == 0 || strncmp(eventName, "sfx_", 4) == 0) {
        glitch::core::stringc soundName(eventName);
        glitch::core::tolower(&soundName[0], &soundName[0]);
        VoxSoundManager::GetInstance()->Play(soundName.c_str(), IComponent::m_gameObject->GetPosition(), 0, false);
    }
    if (strncmp(eventName, "ENV_", 4) == 0 || strncmp(eventName, "env_", 4) == 0) {
        glitch::core::stringc soundName(eventName);
        glitch::core::tolower(&soundName[0], &soundName[0]);
        VoxSoundManager::GetInstance()->PlayEvent(soundName.c_str(), IComponent::m_gameObject->GetPosition(), 0);
    }
}

void PlayerAnimationComponent::AnimationEventCallback(const glitch::collada::STriggeredEvent &event, void *user)
{
    static_cast<PlayerAnimationComponent *>(user)->m_unk_15C.push_back(std::string(event.m_unk_4));
}

void BlendController::updateSync(int time)
{
    bool synced = false;
    for (int i = 0; i < m_unk_8; ++i) {
        CustomSceneNodeAnimatorBlender *blender = getBlendAnimator(i);
        if (m_rootAnimator->m_unk_34[i] <= 0.0f && getWeight(i) > 0.0f) {
            if (blender && blender->hasBlendController()) {
                blender->m_blendController->syncWith(blender->m_blendController->findActiveAnimation(-1), time);
            } else if (!synced && getSetAnimator(i)) {
                syncWith(findActiveAnimation(-1), time);
                synced = true;
            }
        }
        if (getWeight(i) > 0.0f && blender && blender->hasBlendController())
            blender->m_blendController->updateSync(time);
    }
}

template<typename T> inline bool hIsSet(T a) { bool ret0;
ret0 = a ? true : false;
int tmp0 = ((bool)ret0);
bool ret1 = (tmp0);
return ret1; }

void BlendController::syncWith(CustomSceneNodeAnimatorSet *animatorSet, int time)
{
    if (hIsSet(animatorSet))
        m_unk_40 = static_cast<glitch::collada::CTimelineController *>(animatorSet->getTimelineCtrl())->getProgress();
    else
        m_unk_40 = -1.0f;

    for (int i = 0; i < m_unk_8; ++i) {
        if (getWeight(i) > 0.0f || m_rootAnimator->m_unk_34[i] > 0.0f) {
            CustomSceneNodeAnimatorSet *animator = getSetAnimator(i);
            if (hIsSet(animator)) {
                animator->syncTo(animatorSet, time);
            } else {
                CustomSceneNodeAnimatorBlender *blender = getBlendAnimator(i);
                if (hIsSet(blender) && hIsSet(blender->hasBlendController()))
                    blender->m_blendController->syncWith(animatorSet, time);
            }
        }
    }
}

void PlayerAnimationComponent::StateAnimSetSpeed(int index, float speed)
{
    m_unk_7C[AnimStateNode]->getBlendAnimator(index)->m_blendController->setSpeed(speed);
}

void PlayerAnimationComponent::ResetComponent()
{
    SetCurrentWeaponAnimationGroup(1);
    StateAnimStop(0);
    StateAnimStart(0, 1.0f, 0);
    Update(0);
}

void PlayerAnimationComponent::SetCurrentWeaponAnimationGroup(int groupIndex)
{
    m_unk_1A0 = groupIndex;
    for (int i = 0; i < m_unk_174; ++i) {
        m_unk_1C[i]->setAnimation(STATE_ANIM_NAMES[groupIndex][i], m_unk_174 - 5 >= i, 1.0f);
    }
    if (groupIndex == 7) {
        m_unk_7C[17]->setSpeed(0.7f);
    }
}

void BlendController::setSpeed(float speed)
{
    for (int i = 0; i < m_unk_8; ++i) {
        CustomSceneNodeAnimatorSet *animator = getSetAnimator(i);
        if (animator) {
            animator->getTimelineCtrl()->setScale(speed);
        } else {
            CustomSceneNodeAnimatorBlender *blender = getBlendAnimator(i);
            if (blender && blender->hasBlendController())
                blender->m_blendController->setSpeed(speed);
        }
    }
}

void PlayerAnimationComponent::ShootAnimStart(const char *animationName, bool loop, float speed, float weight)
{
    m_unk_7C[ShootingNode]->getSetAnimator(1)->setAnimation(animationName, loop, speed);
    m_unk_7C[ShootingNode]->setWeight(1, weight);
    m_unk_7C[ShootingNode]->setTransition(1, 0);
}

void PlayerAnimationComponent::HurtAnimStart(const char *animationName, bool loop, float speed, float weight)
{
    m_unk_7C[HurtNode]->getSetAnimator(1)->setAnimation(animationName, loop, speed);
    m_unk_7C[HurtNode]->setWeight(1, weight);
}

void PlayerAnimationComponent::CommonAnimStart(const char *animationName, bool loop, float speed, int motionParam)
{
    int animationId = m_unk_18C->getAnimationId(animationName);
    if (animationId >= 0) {
        PlayAnimation(animationId, motionParam, loop, speed);
    }
}

void PlayerAnimationComponent::HurtAnimFinishedCallback(glitch::scene::ITimelineController *timeline, void *userData)
{
    PlayerAnimationComponent *component = static_cast<PlayerAnimationComponent *>(userData);
    if (!timeline->getLoop()) {
        component->m_unk_16E = true;
        component->m_unk_7C[HurtNode]->setWeight(1, 0.0f);
    }
}

void PlayerAnimationComponent::ShootAnimStop()
{
    m_unk_7C[ShootingNode]->setWeight(1, 0.0f);
    m_unk_7C[ShootingNode]->setTransition(1, 300);
}

void PlayerAnimationComponent::TorsoAnimStart(const char *animationName, bool loop, float speed, int duration)
{
    m_unk_16F = false;
    m_unk_74->setAnimation(animationName, loop, speed);
    m_unk_34[0]->m_blendController->setWeight(1, 1.0f);
    m_unk_34[0]->m_blendController->setTransition(1, duration);
}

void PlayerAnimationComponent::SetJumpShootRollTransitionDuration(int duration)
{
    for (int i = 0; i < m_unk_7C[18]->m_unk_8; ++i)
        m_unk_7C[18]->setTransition(i, duration);
}

void PlayerAnimationComponent::SetMotionNode(const char *name)
{
    if (!m_unk_10)
        return;
    glitch::scene::ISceneNode *node = m_unk_10->getSceneNodeFromUID(name);
    m_unk_13C = node;
    if (!node)
        return;
    if (!m_animationSet)
        return;
    for (int trackIndex = 0;
         trackIndex < static_cast<int>(m_animationSet->getAnimatedTrackCount());
         ++trackIndex)
    {
        const glitch::collada::SChannel *track = m_animationSet->getAnimationTrack(trackIndex);
        if (track->m_unk_8 == 1 && strcmp(track->m_unk_4, m_unk_13C->getUID()) == 0)
        {
            m_unk_140 = trackIndex;
            return;
        }
    }
}

void BlendController::SerializeWeights(CMemoryStream *stream)
{
    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        stream->Write(m_rootAnimator->m_unk_34[i]);
        stream->Write(m_unk_18[i]);
    }
}

void BlendController::DeserializeWeights(CMemoryStream *stream)
{
    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        float weight;
        stream->Read(weight);
        m_rootAnimator->m_unk_34[i] = weight;
        stream->Read(m_unk_18[i]);
    }
}

void PlayerAnimationComponent::RotateHead(float pitch, float yaw)
{
    if (m_gameObject)
        return;
    m_unk_180 = glitch::core::min_(glitch::core::max_(pitch, -46.0f), 46.0f);
    m_unk_184 = yaw;
}

bool PlayerAnimationComponent::CommonAnimFinished()
{
    if (m_unk_194 == 0)
        return m_unk_198 || m_unk_7C[AnimStateNode]->getWeight(19) < 0.1;
    else
        return m_unk_199 || m_unk_7C[AnimStateNode]->getWeight(20) < 0.1;
}

bool PlayerAnimationComponent::ShootAnimRunning()
{
    return m_unk_7C[ShootingNode]->getWeight(1) > 0.0f;
}

bool PlayerAnimationComponent::HurtAnimRunning()
{
    return m_unk_7C[HurtNode]->getWeight(1) > 0.0f;
}

bool PlayerAnimationComponent::TorsoAnimRunning()
{
    return m_unk_34[0]->m_unk_34[1] > 0.0f;
}

bool PlayerAnimationComponent::IsReadyToShoot()
{
    glitch::collada::CSceneNodeAnimatorBlender *root = m_unk_7C[22]->m_rootAnimator;
    return root->m_unk_34[0] < 0.2f &&
           root->m_unk_34[4] < 0.2f &&
           root->m_unk_34[8] < 0.2f &&
           root->m_unk_34[12] < 0.2f;
}

bool PlayerAnimationComponent::IsNotReloading()
{
    return m_unk_7C[25]->m_rootAnimator->m_unk_34[1] < 0.2f;
}

void PlayerAnimationComponent::SetFreeLookJumpAnimations(const char *a1, const char *a2,
                                                         const char *a3, const char *a4,
                                                         const char *a5)
{
    m_unk_1C[m_unk_170]->setAnimation(a1, false, 1.0f);
    m_unk_1C[m_unk_170 + 1]->setAnimation(a2, false, 1.0f);
    m_unk_1C[m_unk_170 + 2]->setAnimation(a3, false, 1.0f);
    m_unk_1C[m_unk_170 + 3]->setAnimation(a4, false, 1.0f);
    m_unk_1C[m_unk_170 + 4]->setAnimation(a5, false, 1.0f);
}

void PlayerAnimationComponent::SetMoveIntensities(float *a1, float *a2, float *a3, float *a4, float *a5, float *a6)
{
    int nodes[] = { 4, 16, 17, 5, 6, 7, 12, 13, 14, 15 };
    for (int i = 0; i < 10; ++i) {
        m_unk_7C[nodes[i]]->setWeight(0, a1);
        m_unk_7C[nodes[i]]->setWeight(1, a2);
        m_unk_7C[nodes[i]]->setWeight(2, a3);
        m_unk_7C[nodes[i]]->setWeight(3, a4);
        m_unk_7C[nodes[i]]->setWeight(4, a5);
        m_unk_7C[nodes[i]]->setWeight(5, a6);
    }
}

void PlayerAnimationComponent::SetRollIntensities(float *a1, float *a2, float *a3, float *a4)
{
    m_unk_7C[18]->setWeight(0, a1);
    m_unk_7C[18]->setWeight(1, a2);
    m_unk_7C[18]->setWeight(2, a3);
    m_unk_7C[18]->setWeight(3, a4);
}

void PlayerAnimationComponent::SetFreeLookJumpIntensities(float *a1, float *a2, float *a3, float *a4, float *a5)
{
    m_unk_7C[21]->setWeight(0, a1);
    m_unk_7C[21]->setWeight(1, a2);
    m_unk_7C[21]->setWeight(2, a3);
    m_unk_7C[21]->setWeight(3, a4);
    m_unk_7C[21]->setWeight(4, a5);
}

void BlendController::init(CustomSceneNodeAnimatorBlender *rootAnimator, IComponent *component)
{
    m_rootAnimator = rootAnimator;
    m_playerAnimationComponent = static_cast<PlayerAnimationComponent *>(component);
    m_unk_8 = m_rootAnimator->m_unk_28.size();
    m_unk_C.resize(m_unk_8);
    m_unk_18.resize(m_unk_8);
    m_unk_24.resize(m_unk_8);
    for (int i = 0; i < m_unk_8; ++i) {
        m_unk_C[i] = NULL;
        m_unk_18[i] = 1.0f;
        m_unk_24[i] = -1.0f;
    }
    m_rootAnimator->m_blendController = this;
}

void PlayerAnimationComponent::updateFlatTree(glitch::scene::ISceneNodeAnimator *animator,
                                              float weight)
{
    if (animator->getType() == 11)
    {
        addToFlatTree(static_cast<CustomSceneNodeAnimatorSet *>(animator), weight);
        return;
    }
    if (animator->getType() == 12)
    {
        CustomSceneNodeAnimatorBlender *blender =
            static_cast<CustomSceneNodeAnimatorBlender *>(animator);
        for (int i = 0; i < static_cast<int>(blender->m_unk_28.size()); ++i)
        {
            float childWeight = blender->m_unk_34[i];
            if (__builtin_isgreater(childWeight, 0.0f))
                updateFlatTree(blender->m_unk_28[i], childWeight * weight);
        }
    }
}

void PlayerAnimationComponent::addToFlatTree(CustomSceneNodeAnimatorSet *set, float weight)
{
    float bestWeight = 1.0f;
    int i, bestIndex;
    for (i = 0, bestIndex = 0; i < 5; ++i) {
        if (m_customSceneNodeAnimatorBlender->m_unk_34[i] < bestWeight) {
            bestWeight = m_customSceneNodeAnimatorBlender->m_unk_34[i];
            bestIndex = i;
        }
    }
    if (bestWeight < weight) {
        static_cast<CustomSceneNodeAnimatorSet *>(m_customSceneNodeAnimatorBlender->m_unk_28[bestIndex])->duplicate(set);
        m_customSceneNodeAnimatorBlender->m_unk_34[bestIndex] = weight;
        m_unk_68[bestIndex] = set;
    } else {
        m_customSceneNodeAnimatorBlender->m_unk_28[bestIndex]->getTimelineCtrl();
    }
}

void PlayerAnimationComponent::SetRotationNode(const char *name)
{
    if (!m_unk_10)
        return;

    m_unk_144 = m_unk_10->getSceneNodeFromUID(name);
    if (!m_unk_144)
        return;
    if (!m_animationSet)
        return;

    for (int trackIndex = 0;
         trackIndex < static_cast<int>(m_animationSet->getAnimatedTrackCount()); ++trackIndex)
    {
        const glitch::collada::SChannel *track = m_animationSet->getAnimationTrack(trackIndex);
        if (track->m_unk_8 == 5 && strcmp(track->m_unk_4, m_unk_144->getUID()) == 0)
        {
            m_unk_148 = trackIndex;
            return;
        }
    }
}

void PlayerAnimationComponent::PlayAnimation(int animation, int clipIndex, bool loop, float speed)
{
    ++m_unk_194;
    if (m_unk_194 == 2)
        m_unk_194 = 0;
    m_unk_19C = animation;
    if (m_unk_194 == 0) {
        m_unk_18C->setAnimation(animation, loop, speed);
        m_unk_198 = false;
    } else {
        m_unk_199 = false;
        m_unk_190->setAnimation(animation, loop, speed);
    }

    StateAnimStop(clipIndex);
    StateAnimStart(m_unk_194 == 0 ? 19 : 20, 1.0f, clipIndex);
}

void PlayerAnimationComponent::SetCommonAnimMotionParam(int motionParam)
{
    m_unk_18C->setMotionParam(motionParam);
    m_unk_190->setMotionParam(motionParam);
}

void PlayerAnimationComponent::SaveLoad(CMemoryStream *)
{
}

void PlayerAnimationComponent::SaveSave(CMemoryStream *)
{
}

void PlayerAnimationComponent::SetReloadingAnimScale(float scale)
{
    m_unk_74->getTimelineCtrl()->setScale(scale);
}

float PlayerAnimationComponent::GetReloadingAnimDuration()
{
    return (float)m_unk_74->getTimelineCtrl()->getCurrentClipLength();
}

int PlayerAnimationComponent::GetShootingAnimDuration()
{
    return m_unk_78->getTimelineCtrl()->getCurrentClipLength();
}

int PlayerAnimationComponent::GetCommonAnimDuration()
{
    if (m_unk_194 == 0)
        return m_unk_18C->getTimelineCtrl()->getCurrentClipLength();
    return m_unk_190->getTimelineCtrl()->getCurrentClipLength();
}

void PlayerAnimationComponent::CustomAnim1FinishedCallback(
    glitch::scene::ITimelineController *controller, void *userData)
{
    if (!controller->getLoop())
    {
        PlayerAnimationComponent *component =
            static_cast<PlayerAnimationComponent *>(userData);
        component->m_unk_198 = true;
        component->CustomAnimStop(0, 400);
    }
}

void PlayerAnimationComponent::CustomAnim2FinishedCallback(
    glitch::scene::ITimelineController *controller, void *userData)
{
    if (!controller->getLoop())
    {
        PlayerAnimationComponent *component =
            static_cast<PlayerAnimationComponent *>(userData);
        component->m_unk_199 = true;
        component->CustomAnimStop(1, 400);
    }
}

void PlayerAnimationComponent::CustomAnimStop(int which, int duration)
{
    int index = which == 0 ? 19 : 20;
    m_unk_7C[AnimStateNode]->setWeight(index, 0.0f);
    m_unk_7C[AnimStateNode]->setTransition(index, duration);
}

bool PlayerAnimationComponent::TorsoAnimFinished()
{
    return m_unk_16F;
}

void PlayerAnimationComponent::TorsoAnimFinishedCallback(glitch::scene::ITimelineController *timeline, void *user)
{
    PlayerAnimationComponent *component = static_cast<PlayerAnimationComponent *>(user);
    if (!timeline->getLoop())
    {
        component->m_unk_16F = true;
        component->TorsoAnimStop(200);
    }
}

void PlayerAnimationComponent::TorsoAnimStop(int duration)
{
    m_unk_34[0]->m_blendController->setWeight(1, 0.0f);
    m_unk_34[0]->m_blendController->setTransition(1, duration);
}

void PlayerAnimationComponent::SetShootAnimScale(float scale)
{
    m_unk_78->getTimelineCtrl()->setScale(scale);
}

bool PlayerAnimationComponent::StateAnimFinished()
{
    return m_unk_16C;
}

void PlayerAnimationComponent::StateAnimStop(int duration)
{
    for (int i = 0; i < AnimStateNode; ++i) {
        m_unk_7C[AnimStateNode]->setWeight(i, 0.0f);
        m_unk_7C[AnimStateNode]->setTransition(i, duration);
    }
}

void PlayerAnimationComponent::StateAnimStart(int index, float weight, int duration)
{
    m_unk_7C[AnimStateNode]->setWeight(index, weight);
    m_unk_7C[AnimStateNode]->setTransition(index, duration);
}

void PlayerAnimationComponent::SetHeadRotationTarget(CGameObject *target)
{
    m_gameObject = target;
    if (!target)
        m_unk_180 = 0.0f;
}

void PlayerAnimationComponent::ReInit()
{
}

void PlayerAnimationComponent::Init()
{
}

int PlayerAnimationComponent::GetType() const
{
    return 0x20;
}

void PlayerAnimationComponent::ShootAnimFinishedCallback(glitch::scene::ITimelineController *timeline, void *user)
{
    PlayerAnimationComponent *component = static_cast<PlayerAnimationComponent *>(user);
    if (!timeline->getLoop())
    {
        component->m_unk_16D = true;
        component->ShootAnimStop();
    }
}

void PlayerAnimationComponent::StateAnimFinishedCallback(glitch::scene::ITimelineController *timeline, void *user)
{
    PlayerAnimationComponent *component = static_cast<PlayerAnimationComponent *>(user);
    if (!timeline->getLoop())
        component->m_unk_16C = true;
}

CustomSceneNodeAnimatorSet *BlendController::getSetAnimator(int index)
{
    if (m_rootAnimator->m_unk_28[index]->getType() == glitch::scene::ESNAT_CUSTOM_SET)
        return static_cast<CustomSceneNodeAnimatorSet *>(m_rootAnimator->m_unk_28[index]);
    return NULL;
}

CustomSceneNodeAnimatorBlender *BlendController::getRootAnimator()
{
    return m_rootAnimator;
}

void BlendController::setTransition(int index, int duration)
{
    m_unk_24[index] = duration ? 1.0f / static_cast<float>(duration) : -1.0f;
}

float BlendController::getWeight(int index)
{
    float *weight = m_unk_C[index];
    if (weight)
        return *weight;
    return m_unk_18[index];
}

void BlendController::setWeight(int index, float *weight)
{
    m_unk_C[index] = weight;
}

void BlendController::setWeight(int index, float weight)
{
    m_unk_18[index] = weight;
    m_unk_C[index] = NULL;
}

void BlendController::update(int dt)
{
    if (!m_rootAnimator)
        return;

    for (int i = 0; i < m_unk_8; ++i) {
        float target = getWeight(i);
        if (m_unk_24[i] < 0.0f) {
            m_rootAnimator->m_unk_34[i] = target;
        } else {
            float current = m_rootAnimator->m_unk_34[i];
            if (current < target)
                m_rootAnimator->m_unk_34[i] = glitch::core::min_(target, current + m_unk_24[i] * dt);
            else if (current > target)
                m_rootAnimator->m_unk_34[i] = glitch::core::max_(target, current - m_unk_24[i] * dt);
        }
    }
}

BlendController::BlendController()
    : m_blendController(NULL),
      m_unk_4(-1),
      m_unk_8(0),
      m_rootAnimator(NULL)
{
}


static inline CustomSceneNodeAnimatorSet *getSetAnimatorInline(BlendController *c, int index)
{
    if (c->m_rootAnimator->m_unk_28[index]->getType() == 0xb)
        return (CustomSceneNodeAnimatorSet *)(c->m_rootAnimator->m_unk_28[index]);
    return NULL;
}

static inline BlendController *findRootController(BlendController *c)
{
    while (c->m_blendController)
        c = c->m_blendController;
    return c;
}

CustomSceneNodeAnimatorSet *BlendController::findActiveAnimation(int type)
{
    BlendController *controller = this;
    if (type < 0) {
        type = controller->m_unk_4;
        if (type < 0)
            return NULL;

        controller = findRootController(controller);
    }

    for (int i = 0; i < m_unk_8; ++i) {
        if (!(controller->m_rootAnimator->m_unk_34[i] > 0.0f))
            continue;

        CustomSceneNodeAnimatorSet *animator = NULL;
        if (controller->m_rootAnimator->m_unk_28[i]->getType() == 0xb)
            animator = (CustomSceneNodeAnimatorSet *)controller->m_rootAnimator->m_unk_28[i];
        if (animator) {
            if (type == controller->m_unk_4)
                return animator;
            continue;
        }

        if (controller->m_rootAnimator->m_unk_28[i]->getType() == 0xc) {
            CustomSceneNodeAnimatorBlender *blender =
                static_cast<CustomSceneNodeAnimatorBlender *>(controller->m_rootAnimator->m_unk_28[i]);
            if (blender && blender->hasBlendController()) {
                CustomSceneNodeAnimatorSet *active =
                    blender->m_blendController->findActiveAnimation(type);
                if (active)
                    return active;
            }
        }
    }

    return NULL;
}


BlendController::~BlendController()
{
}
